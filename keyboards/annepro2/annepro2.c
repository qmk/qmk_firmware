/* Copyright 2021 OpenAnnePro community
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#include "hal.h"
#include "annepro2.h"
#include "annepro2_ble.h"
#include "spi_master.h"

#ifdef ANNEPRO2_LED_MCU_ENABLE
#    include "ap2_led.h"
#    include "protocol.h"
#endif

#ifdef AP2D_RGB_CS_PIN
#    include "annepro2_ap2d.h"
#endif

#ifndef ANNEPRO2_IAP_MAGIC_LOCATION
#    define ANNEPRO2_IAP_MAGIC_LOCATION 0x20001ffc
#endif

#define IAP_MAGIC_VALUE 0x0000fab2

#ifdef ANNEPRO2_LED_MCU_ENABLE
static const SerialConfig led_uart_init_config = {
    .speed = 115200,
};

#    ifndef LED_UART_BAUD_RATE
#        define LED_UART_BAUD_RATE 115200
#    endif  // LED_UART_BAUD_RATE

static const SerialConfig led_uart_runtine_config = {
    .speed = LED_UART_BAUD_RATE,
};
#endif

#ifdef ANNEPRO2_LED_MCU_ENABLE
static uint8_t led_mcu_wakeup[11] = {0x7b, 0x10, 0x43, 0x10, 0x03, 0x00, 0x00, 0x7d, 0x02, 0x01, 0x02};
#endif

#if defined(ANNEPRO2_LED_MCU_ENABLE) && defined(RGB_MATRIX_ENABLE)
static uint8_t led_enabled = 1;
#endif

void mcu_reset(void) {
    __disable_irq();
    NVIC_SystemReset();
}

void bootloader_jump(void) {
#ifdef ANNEPRO2_LED_MCU_ENABLE
    // Send msg to shine to boot into IAP
    ap2_set_IAP();

    // wait for shine to boot into IAP
    wait_ms(15);
#endif

#ifdef AP2D_RGB_CS_PIN
    // Bootmagic runs before the BLE UART is started, and only the main MCU is
    // updated here, so leave BLE alone. Detach first so the host re-enumerates.
    usbDisconnectBus(&USBD1);
    wait_ms(50);
#else
    // Load ble into IAP
    annepro2_ble_bootload();
    wait_ms(15);
#endif

    // Magic key to set keyboard to IAP
    // It’s from reversing original boot loader
    // If value is that it stays in boot loader aka IAP
    *((uint32_t *)ANNEPRO2_IAP_MAGIC_LOCATION) = IAP_MAGIC_VALUE;

    // Load the main MCU into IAP
    __disable_irq();
    NVIC_SystemReset();
}

void keyboard_pre_init_kb(void) {
#ifdef ANNEPRO2_LED_MCU_ENABLE
    // Start LED UART
    sdStart(&SD0, &led_uart_init_config);
    /* Let the LED chip settle a bit before switching the mode.
     * That helped at least one person. */
    wait_ms(15);
    sdWrite(&SD0, led_mcu_wakeup, sizeof(led_mcu_wakeup));

    // wait to receive response from wakeup
    wait_ms(15);

    proto_init(&proto, led_command_callback);

    // loop to clear out receive buffer from shine wakeup
    while (!sdGetWouldBlock(&SD0)) sdGet(&SD0);

    sdStart(&SD0, &led_uart_runtine_config);
#endif

#ifdef AP2D_AUX_POWER_PINS
    static const pin_t power_pins[] = AP2D_AUX_POWER_PINS;
    for (uint8_t i = 0; i < ARRAY_SIZE(power_pins); i++) {
        gpio_write_pin_high(power_pins[i]);
        palSetLineMode(power_pins[i], AP2D_GPIO_OUTPUT);
    }
#endif
    keyboard_pre_init_user();
}

void keyboard_post_init_kb(void) {
    annepro2_ble_init();

#if defined(ANNEPRO2_LED_MCU_ENABLE) && defined(RGB_MATRIX_ENABLE)
    ap2_led_set_manual_control(1);
    ap2_led_enable();
#endif

    keyboard_post_init_user();
}

#if defined(AP2D_RGB_CS_PIN) && defined(RGB_MATRIX_ENABLE)
void suspend_power_down_kb(void) {
    ap2d_rgb_power_down();
    suspend_power_down_user();
}

void suspend_wakeup_init_kb(void) {
    ap2d_rgb_power_up();
    suspend_wakeup_init_user();
}

/* Bluetooth status on the number key of the slot. */
static annepro2_ble_status_t ble_indicator_status = ANNEPRO2_BLE_STATUS_IDLE;
static uint8_t               ble_indicator_slot;
static uint32_t              ble_indicator_timer;

void annepro2_ble_status_changed_kb(annepro2_ble_status_t status, uint8_t slot) {
    ble_indicator_status = status;
    ble_indicator_slot   = slot;
    ble_indicator_timer  = timer_read32();
    annepro2_ble_status_changed_user(status, slot);
}

static uint32_t battery_timer;
static uint8_t  battery_percent;
static bool     battery_shown;

/* Overlay for the keys 1 to 0: status of a Bluetooth slot or the battery level. */
enum { OVERLAY_NONE, OVERLAY_OFF, OVERLAY_RED, OVERLAY_GREEN, OVERLAY_BLUE, OVERLAY_YELLOW };
#define OVERLAY_KEYS 10

static void ap2d_overlay_set(uint8_t key, uint8_t color) {
    static const uint8_t rgb[][3] = {{0, 0, 0}, {0, 0, 0}, {0xFF, 0, 0}, {0, 0xFF, 0}, {0, 0, 0xFF}, {0xFF, 0x90, 0}};
    rgb_matrix_set_color(g_led_config.matrix_co[0][key + 1], rgb[color][0], rgb[color][1], rgb[color][2]);
}

static void ap2d_overlay(uint8_t colors[OVERLAY_KEYS]) {
    memset(colors, OVERLAY_NONE, OVERLAY_KEYS);

    if (battery_shown && timer_elapsed32(battery_timer) >= 3000) {
        battery_shown = false;
    }
    if (battery_shown) {
        const uint8_t color = battery_percent >= 50 ? OVERLAY_GREEN : battery_percent >= 30 ? OVERLAY_YELLOW : OVERLAY_RED;
        for (uint8_t i = 0; i < OVERLAY_KEYS; i++) {
            colors[i] = i == 0 || battery_percent >= (i + 1) * 10 ? color : OVERLAY_OFF;
        }
    }

    const uint32_t elapsed = timer_elapsed32(ble_indicator_timer);
    uint32_t       duration;
    uint16_t       half_period;
    uint8_t        color;

    switch (ble_indicator_status) {
        case ANNEPRO2_BLE_STATUS_ADVERTISING: // pairing, slow
            duration    = 60000;
            half_period = 300;
            color       = OVERLAY_BLUE;
            break;
        case ANNEPRO2_BLE_STATUS_CONNECTING: // switching, fast
            duration    = 5000;
            half_period = 80;
            color       = OVERLAY_GREEN;
            break;
        case ANNEPRO2_BLE_STATUS_CONNECTED:
            duration    = 800;
            half_period = 80;
            color       = OVERLAY_GREEN;
            break;
        case ANNEPRO2_BLE_STATUS_FAILED: // solid
            duration    = 1000;
            half_period = 1000;
            color       = OVERLAY_RED;
            break;
        default:
            return;
    }
    if (elapsed >= duration) {
        ble_indicator_status = ANNEPRO2_BLE_STATUS_IDLE;
        return;
    }
    colors[ble_indicator_slot] = (elapsed / half_period) % 2 == 0 ? color : OVERLAY_OFF;
}

/* Indicators are not rendered while the RGB matrix is turned off. */
void housekeeping_task_kb(void) {
    static uint8_t shown[OVERLAY_KEYS];
    uint8_t        colors[OVERLAY_KEYS];

    if (rgb_matrix_is_enabled() || rgb_matrix_get_suspend_state()) {
        memset(shown, OVERLAY_NONE, sizeof(shown));
        return;
    }

    ap2d_overlay(colors);
    if (memcmp(colors, shown, sizeof(shown)) == 0) {
        return;
    }
    for (uint8_t i = 0; i < OVERLAY_KEYS; i++) {
        ap2d_overlay_set(i, colors[i]);
    }
    memcpy(shown, colors, sizeof(shown));
    rgb_matrix_update_pwm_buffers();
}

bool rgb_matrix_indicators_kb(void) {
    if (!rgb_matrix_indicators_user()) {
        return false;
    }
    if (host_keyboard_led_state().caps_lock) {
        const uint8_t caps_led = g_led_config.matrix_co[2][0];
        rgb_matrix_set_color(caps_led, 0xFF, 0xFF, 0xFF);
    }
    uint8_t colors[OVERLAY_KEYS];
    ap2d_overlay(colors);
    for (uint8_t i = 0; i < OVERLAY_KEYS; i++) {
        if (colors[i] != OVERLAY_NONE) {
            ap2d_overlay_set(i, colors[i]);
        }
    }
    return true;
}

static void ap2d_rgb_process_keycode(uint16_t keycode) {
    const bool shift = get_mods() & MOD_MASK_SHIFT;
    const bool ctrl  = get_mods() & MOD_MASK_CTRL;

    switch (keycode) {
        case KC_AP2_BATTERY:
            battery_shown = !battery_shown;
            if (battery_shown) {
                battery_percent = ap2d_battery_percent();
                battery_timer   = timer_read32();
            }
            break;
        case KC_AP_LED_ON:
            rgb_matrix_enable();
            break;
        case KC_AP_LED_OFF:
            rgb_matrix_disable();
            break;
        case KC_AP_LED_TOG:
            rgb_matrix_toggle();
            break;
        case KC_AP_LED_NEXT_PROFILE:
            rgb_matrix_step();
            break;
        case KC_AP_LED_PREV_PROFILE:
            rgb_matrix_step_reverse();
            break;
        case KC_AP_LED_NEXT_INTENSITY:
            rgb_matrix_increase_val();
            break;
        case KC_AP_LED_SPEED:
            rgb_matrix_increase_speed();
            break;
        /* Same modifiers as on C15/C18. */
        case KC_AP_RGB_VAI:
            if (shift) {
                rgb_matrix_increase_hue();
            } else if (ctrl) {
                rgb_matrix_decrease_hue();
            } else {
                rgb_matrix_increase_val();
            }
            break;
        case KC_AP_RGB_VAD:
            if (shift) {
                rgb_matrix_increase_sat();
            } else if (ctrl) {
                rgb_matrix_decrease_sat();
            } else {
                rgb_matrix_decrease_val();
            }
            break;
        case KC_AP_RGB_TOG:
            if (shift) {
                rgb_matrix_increase_speed();
            } else if (ctrl) {
                rgb_matrix_decrease_speed();
            } else {
                rgb_matrix_toggle();
            }
            break;
        case KC_AP_RGB_MOD:
            if (!rgb_matrix_is_enabled()) {
                rgb_matrix_enable();
            } else if (ctrl) {
                rgb_matrix_step_reverse();
            } else {
                rgb_matrix_step();
            }
            break;
    }
}
#endif

void matrix_scan_kb(void) {
    annepro2_ble_task();

#ifdef ANNEPRO2_LED_MCU_ENABLE
    /* While there's data from LED keyboard sent - read it. */
    while (!sdGetWouldBlock(&SD0)) {
        uint8_t byte = sdGet(&SD0);
        proto_consume(&proto, byte);
    }
#endif

    matrix_scan_user();
}

bool process_record_kb(uint16_t keycode, keyrecord_t *record) {
    if (record->event.pressed) {
#ifdef ANNEPRO2_LED_MCU_ENABLE
        if (ap2_led_status.matrix_enabled && ap2_led_status.is_reactive) {
            ap2_led_forward_keypress(record->event.key.row, record->event.key.col);
        }
#endif

        if (!annepro2_ble_process_record(keycode, record)) {
            return false;
        }

        switch (keycode) {
#ifdef ANNEPRO2_LED_MCU_ENABLE
            case KC_AP_LED_OFF:
                ap2_led_disable();
                break;

            case KC_AP_LED_ON:
                if (ap2_led_status.matrix_enabled) {
                    ap2_led_next_profile();
                } else {
                    ap2_led_enable();
                }
                ap2_led_reset_foreground_color();
                break;

            case KC_AP_LED_TOG:
                if (ap2_led_status.matrix_enabled) {
                    ap2_led_disable();
                } else {
                    ap2_led_enable();
                    ap2_led_reset_foreground_color();
                }
                break;

            case KC_AP_LED_NEXT_PROFILE:
                ap2_led_next_profile();
                ap2_led_reset_foreground_color();
                break;

            case KC_AP_LED_PREV_PROFILE:
                ap2_led_prev_profile();
                ap2_led_reset_foreground_color();
                break;

            case KC_AP_LED_NEXT_INTENSITY:
                ap2_led_next_intensity();
                ap2_led_reset_foreground_color();
                return false;

            case KC_AP_LED_SPEED:
                ap2_led_next_animation_speed();
                ap2_led_reset_foreground_color();
                return false;
#    ifdef RGB_MATRIX_ENABLE
            case QK_RGB_MATRIX_TOGGLE:
                if(rgb_matrix_is_enabled()) ap2_led_disable();
                else ap2_led_enable();
                return true;

            case KC_AP_RGB_VAI:
                if (record->event.pressed) {
                    if (get_mods() & MOD_MASK_SHIFT) {
                        rgb_matrix_increase_hue();
                        return false;
                    } else if (get_mods() & MOD_MASK_CTRL) {
                        rgb_matrix_decrease_hue();
                        return false;
                    } else {
                        rgb_matrix_increase_val();
                    }
                }
                return true;

            case KC_AP_RGB_VAD:
                if (record->event.pressed) {
                    if (get_mods() & MOD_MASK_SHIFT) {
                        rgb_matrix_increase_sat();
                        return false;
                    } else if (get_mods() & MOD_MASK_CTRL) {
                        rgb_matrix_decrease_sat();
                        return false;
                    } else {
                        rgb_matrix_decrease_val();
                    }
                }
                return true;

            case KC_AP_RGB_TOG:
                if (record->event.pressed) {
                    if (get_mods() & MOD_MASK_SHIFT) {
                        rgb_matrix_increase_speed();
                        return false;
                    } else if (get_mods() & MOD_MASK_CTRL) {
                        rgb_matrix_decrease_speed();
                        return false;
                    } else {
                        if (led_enabled) {
                            ap2_led_disable();
                            rgb_matrix_disable();
                            led_enabled = 0;
                        } else {
                            ap2_led_enable();
                            rgb_matrix_enable();
                            led_enabled = 1;
                        }
                        return true;
                    }
                }
                return true;

            case KC_AP_RGB_MOD:
                if (record->event.pressed) {
                    if (get_mods() & MOD_MASK_CTRL) {
                        rgb_matrix_step_reverse();
                        return false;
                    } else {
                        rgb_matrix_step();
                    }
                }
                return true;
#    endif

            default:
                break;
#else
            case KC_AP_LED_ON:
            case KC_AP_LED_OFF:
            case KC_AP_LED_TOG:
            case KC_AP_LED_NEXT_PROFILE:
            case KC_AP_LED_PREV_PROFILE:
            case KC_AP_LED_NEXT_INTENSITY:
            case KC_AP_LED_SPEED:
            case KC_AP_RGB_VAI:
            case KC_AP_RGB_VAD:
            case KC_AP_RGB_TOG:
            case KC_AP_RGB_MOD:
            case KC_AP2_BATTERY:
#    if defined(AP2D_RGB_CS_PIN) && defined(RGB_MATRIX_ENABLE)
                ap2d_rgb_process_keycode(keycode);
#    endif
                return false;

            default:
                break;
#endif
        }
    } else if (!annepro2_ble_process_record(keycode, record)) {
        return false;
    }
    return process_record_user(keycode, record);
}
