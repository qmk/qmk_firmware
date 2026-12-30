// SPDX-License-Identifier: GPL-2.0-or-later
#include QMK_KEYBOARD_H
#include "host.h"
#include "uart.h"
#ifdef RAW_ENABLE
#    include "raw_hid.h"
#endif
#include "radio.h"

static host_driver_t *usb;
static bool           lamp_test, service, pairing, started;
static enum { WD_ACTIVE, WD_PREPARE, WD_SLEEPING, WD_RESTORE } stage;
static uint8_t  sleep_mode;
static uint32_t stage_at;
static uint32_t startup, link_at, power_at, poll_at;
static uint8_t  samples, probes;
static uint16_t low_count;
static uint32_t critical_since;
static float    filtered = 100.0f;

bool bootmagic_should_reset(void) {
    bool ctrl = matrix_get_row(5) & 1, esc = matrix_get_row(0) & 1;
    service   = ctrl && esc;
    lamp_test = ctrl && !esc;
    return esc && !ctrl;
}

bool dip_switch_update_kb(uint8_t index, bool active) {
    if (!index) {
        default_layer_set(active ? 4 : 1);
        clear_keyboard();
    }
    return dip_switch_update_user(index, active);
}
static uint8_t  slot = 1, position, candidate, held_mode, hue_index, accent;
static uint32_t changed, pressed_at, reset_at, last_activity;
static bool     battery, reset_held, highlight, win_lock, idle;
#ifdef WD75_FACTORY_KEYS
static bool alt_tab;
#endif

void wd_tx(const uint8_t *data, uint8_t size) {
    uart_transmit(data, size);
}
#ifdef RAW_ENABLE
void wd_raw(uint8_t *data, uint8_t size) {
    raw_hid_receive(data, size);
}
#endif

static uint8_t radio_leds(void) {
    return wd.state == 2 ? wd.leds : 0;
}
static void keyboard_out(report_keyboard_t *r) {
    uint8_t data[8] = {r->mods, 0};
    memcpy(data + 2, r->keys, 6);
    wd_report(0xa1, data, sizeof data);
}
static void nkro_out(report_nkro_t *r) {
    wd_nkro(r->mods, r->bits, sizeof r->bits);
}
static void mouse_out(report_mouse_t *r) {
    wd_report(0xa8, (uint8_t[]){r->buttons, r->x, r->y, r->h, r->v}, 5);
}
static void extra_out(report_extra_t *r) {
    uint16_t u = r->usage;
    if (r->report_id == REPORT_ID_SYSTEM) {
        uint8_t mask = u >= 0x81 && u <= 0x83 ? 1u << (u - 0x81) : 0;
        wd_report(0xa4, &mask, 1);
    } else {
        wd_report(0xa3, (uint8_t[]){u, u >> 8}, 2);
    }
}
#ifdef RAW_ENABLE
static void raw_out(uint8_t *data, uint8_t len) {
    if (len != 32) {
        return;
    }
    uint8_t packet[34] = {0x61, 32};
    memcpy(packet + 2, data, len);
    wd_report(0xaf, packet, sizeof packet);
}
#endif

static host_driver_t wireless = {
    .keyboard_leds = radio_leds,
    .send_keyboard = keyboard_out,
    .send_nkro     = nkro_out,
    .send_mouse    = mouse_out,
    .send_extra    = extra_out,
#ifdef RAW_ENABLE
    .send_raw_hid = raw_out,
#endif
};

static void save_settings(void) {
    eeconfig_update_kb(0x75000000u | slot | (win_lock << 8) | (highlight << 9) | (accent << 10));
}

static void select_mode(uint8_t mode, bool pair) {
    if (!usb || (mode == wd.mode && !pair)) {
        return;
    }
    clear_keyboard();
    held_mode = 0;
    battery   = false;
    if (mode && mode <= 3 && slot != mode) {
        slot = mode;
        save_settings();
    }
    gpio_write_pin(B15, mode != 0);
    host_set_driver(mode ? &wireless : usb);
    rgb_matrix_set_suspend_state(false);
    wd_select(mode, pair);
    pairing = pair;
    link_at = timer_read32();
    stage   = WD_ACTIVE;
    idle    = false;
    gpio_write_pin_high(B2);
    last_activity = timer_read32();
}

void keyboard_pre_init_kb(void) {
    gpio_set_pin_input_high(B4);
    gpio_set_pin_input_high(B7);
    gpio_set_pin_input(A3);
    gpio_write_pin_high(B2);
    gpio_set_pin_output(B2);
    gpio_write_pin_low(B15);
    gpio_set_pin_output(B15);
    gpio_write_pin_high(A4);
    gpio_set_pin_output(A4);
    keyboard_pre_init_user();
}

void keyboard_post_init_kb(void) {
    uint32_t cfg = eeconfig_read_kb();
    if ((cfg >> 24) == 0x75 && (cfg & 255) >= 1 && (cfg & 255) <= 3) {
        slot      = cfg & 255;
        win_lock  = cfg & 256;
        highlight = cfg & 512;
        accent    = ((cfg >> 10) & 7) % 7;
    }
    wd.battery = wd.status = 100;
    uart_init(115200);
    startup = timer_read32();
    wd_command(0x70);
    keyboard_post_init_user();
}

_Static_assert(RGB_MATRIX_EFFECT_MAX == 18, "Expected the 17 WD75 lighting modes");
static const uint8_t palette[][2] = {{0, 255}, {11, 176}, {170, 255}, {43, 255}, {234, 128}, {30, 218}, {191, 255}};

static void wake_radio(void) {
    if (stage == WD_ACTIVE) {
        return;
    }
    stage   = WD_ACTIVE;
    idle    = false;
    link_at = last_activity = timer_read32();
    gpio_write_pin_high(B2);
    rgb_matrix_set_suspend_state(false);
    if (wd.mode && wd.state != 2) {
        wd_command(wd.mode == 6 ? 0x30 : 0x30 + wd.mode);
    }
}

bool process_record_kb(uint16_t code, keyrecord_t *record) {
    if (service) {
        if (record->event.pressed && code >= KC_1 && code <= KC_3) {
            wd_service(code - KC_1);
        }
        return false;
    }
    if (stage != WD_ACTIVE && sleep_mode) {
        return false;
    }
    if (!process_record_user(code, record)) {
        return false;
    }
    if (lamp_test) {
        return false;
    }
    bool down     = record->event.pressed;
    last_activity = timer_read32();
    wake_radio();

    if (code >= QK_BLUETOOTH_PROFILE1 && code <= QK_BLUETOOTH_PROFILE3) {
        code = QK_KB_1 + code - QK_BLUETOOTH_PROFILE1;
    } else if (code == QK_OUTPUT_2P4GHZ) {
        code = QK_KB_4;
    }
#ifdef WD75_FACTORY_KEYS
    if (code == QK_CLEAR_EEPROM) {
        reset_held = down;
        reset_at   = last_activity;
        return false;
    }
    if (code == KC_LGUI && win_lock && get_highest_layer(default_layer_state) == 0) {
        return false;
    }
    if (code == KC_CONTROL_PANEL) {
        if (!layer_state_is(1) && !alt_tab) {
            return true;
        }
        if (down) {
            register_code(KC_LALT);
            register_code(KC_TAB);
            alt_tab = true;
        } else {
            unregister_code(KC_TAB);
        }
        return false;
    }
    if (code == MO(1) && !down && alt_tab) {
        unregister_code(KC_TAB);
        unregister_code(KC_LALT);
        alt_tab = false;
    }
    if (code == KC_MY_COMPUTER || code == KC_MISSION_CONTROL || code == KC_LAUNCHPAD || (code == KC_WWW_SEARCH && (get_highest_layer(default_layer_state) == 2))) {
        uint16_t mapped = code == KC_MY_COMPUTER ? G(KC_D) : code == KC_WWW_SEARCH ? G(KC_SPACE) : code == KC_MISSION_CONTROL ? C(KC_UP) : C(KC_DOWN);
        if (down) {
            register_code16(mapped);
        } else {
            unregister_code16(mapped);
        }
        return false;
    }
#else
    if (code < QK_KB_1 || code > QK_KB_4) {
        return true;
    }
#endif
    if (code < QK_KB_0 || code > QK_KB_17) {
        return true;
    }
    uint8_t k = code - QK_KB_0;
    if (!k) {
        battery = down && wd.mode && !gpio_read_pin(A3);
    } else if (k <= 4) {
        uint8_t m = k == 4 ? 6 : k;
        if (down && ((m == 6 && position == 2) || (m != 6 && position == 1))) {
            select_mode(m, false);
            held_mode  = m;
            pressed_at = last_activity;
        } else if (!down && held_mode == m) {
            held_mode = 0;
        }
    } else if (down) {
        bool shift = get_mods() & MOD_MASK_SHIFT;
        switch (k) {
            case 5:
                win_lock = !win_lock;
                save_settings();
                break;
            case 6:
                rgb_matrix_enable();
                break;
            case 7:
                rgb_matrix_disable();
                break;
            case 8:
                rgb_matrix_toggle();
                if (rgb_matrix_is_enabled() && !rgb_matrix_get_val()) {
                    rgb_matrix_sethsv(rgb_matrix_get_hue(), rgb_matrix_get_sat(), 35);
                }
                break;
            case 9:
                if (shift) {
                    rgb_matrix_step_reverse();
                } else {
                    rgb_matrix_step();
                }
                break;
            case 10:
                hue_index = (hue_index + 1) % 7;
                rgb_matrix_sethsv(palette[hue_index][0], palette[hue_index][1], rgb_matrix_get_val());
                break;
            case 11:
                rgb_matrix_enable();
                rgb_matrix_increase_val();
                break;
            case 12:
                rgb_matrix_decrease_val();
                if (!rgb_matrix_get_val()) {
                    rgb_matrix_disable();
                }
                break;
            case 13:
                if (shift) {
                    rgb_matrix_decrease_speed();
                } else {
                    rgb_matrix_increase_speed();
                }
                break;
            case 14:
                if (shift) {
                    rgb_matrix_increase_speed();
                } else {
                    rgb_matrix_decrease_speed();
                }
                break;
            case 15:
                highlight = !highlight;
                save_settings();
                break;
            case 16:
                accent = (accent + 1) % 7;
                save_settings();
                break;
            case 17:
                if (position == 2) {
                    wd_command(0x30);
                }
                break;
        }
    }
    return false;
}

static bool matrix_busy(void) {
    for (int row = 0; row < MATRIX_ROWS; row++) {
        if (matrix_get_row(row)) {
            return true;
        }
    }
    return false;
}

/* 508C and 43D8 run distinct one-second tasks. 5E is an input sample, */
/* 5C is the display percentage. The version gate applies to 71 and A7. */
static void power_task(uint32_t now) {
    bool plugged = gpio_read_pin(A3);
    if (idle || !wd_empty()) {
        return;
    }
    if (!wd.version && probes < 10) {
        probes++;
        wd_command(0x70);
        return;
    }
    if (now - power_at > 1000) {
        power_at = now;
        wd_command(plugged ? 0x64 : 0x65);
        if (wd.version > 54) {
            wd_command(0x71);
            if (!plugged && wd.status) {
                wd_command(0x71);
                unsigned sample = wd.status;
                if (rgb_matrix_is_enabled()) {
                    sample = MIN(100u, (unsigned)(sample / 0.76f));
                }
                float value = (float)(0.1 * sample + 0.9 * filtered);
                if (samples < 4) {
                    samples++;
                    filtered = sample;
                } else if (value < filtered && filtered - value < 2.0f) {
                    filtered = value;
                }
                uint8_t percent = MIN(100u, (unsigned)filtered);
                wd_report(0xa7, &percent, 1);
            }
        }
    }
    if (wd.mode && wd.version && now - poll_at >= 3000) {
        poll_at = now;
        wd_command(0x53);
    }
}

void housekeeping_task_kb(void) {
    if (!usb) {
        usb = host_get_driver();
    }
    uint32_t now = timer_read32();
    gpio_write_pin(A4, !gpio_read_pin(A3) && !idle);
    if (lamp_test && now - startup > 30000) {
        lamp_test = false;
    }
    if (!started && now - startup >= 100) {
        started = true;
        wd_command(0x55);
        wd_command(0x57);
    }
    uint8_t sw = (gpio_read_pin(B4) ? 2 : 0) | (gpio_read_pin(B7) ? 1 : 0);
    if (sw != candidate) {
        candidate = sw;
        changed   = now;
    } else if (started && sw && sw != position && now - changed > 50 && usb) {
        position = sw;
        select_mode(sw == 3 ? 0 : sw == 2 ? 6 : slot, false);
    }
    if (reset_held && now - reset_at >= 3000) {
        eeconfig_init();
        soft_reset_keyboard();
    }
    if (held_mode && now - pressed_at >= 3000) {
        select_mode(held_mode, true);
    }
    for (int i = 0; i < 64 && uart_available(); i++) {
        wd_receive(uart_read(), now);
    }
    /* A complete VIA request counts as activity even without a key press. */
    /* Keep charging-only wake rules for critical battery and detached USB. */
    if (wd.via_activity) {
        wd.via_activity = false;
        if (stage == WD_ACTIVE || !sleep_mode) {
            wake_radio();
            now           = timer_read32();
            last_activity = link_at = now;
            wd.power_event          = 0;
        }
    }
    if (!wd_receiving(now)) {
        power_task(now);
    }
    wd_tick(now);
    uint8_t event  = wd.power_event;
    wd.power_event = 0;
    bool plugged   = gpio_read_pin(A3);
    if (wd.battery > 1 || plugged) {
        critical_since = 0;
    } else if (!critical_since) {
        critical_since = now;
    }
    bool critical     = critical_since && now - critical_since > 5000;
    bool detached     = started && position == 3 && !plugged;
    bool disconnected = wd.state != 2 && now - link_at >= 120000;
    bool timeout      = wd.mode && (event == 2 || disconnected || now - last_activity >= 180000);
    if (stage == WD_ACTIVE) {
        if (!critical && !detached && !timeout) {
            return;
        }
        sleep_mode = critical ? 2 : detached ? 1 : 0;
        stage      = WD_PREPARE;
        stage_at   = now;
        return;
    }
    if (stage != WD_RESTORE && (sleep_mode ? plugged : event == 1)) {
        stage    = WD_RESTORE;
        stage_at = now;
    }
    if (now - stage_at < 200) {
        return;
    }
    if (stage == WD_RESTORE) {
        wake_radio();
    } else if (stage == WD_PREPARE) {
        if (!sleep_mode && matrix_busy()) {
            return;
        }
        idle = true;
        rgb_matrix_set_suspend_state(true);
        gpio_write_pin_low(B2);
        if (wd.mode && wd.state != 2) {
            wd_command(0x11);
        }
        stage    = WD_SLEEPING;
        stage_at = now;
    } else if (wd_empty() && !wd_receiving(now) && !uart_available() && (sleep_mode || !matrix_busy())) {
        if (wd_wakes(sleep_mode, wd_wait_activity(sleep_mode))) {
            stage    = WD_RESTORE;
            stage_at = timer_read32();
        }
    }
}

bool rgb_matrix_indicators_kb(void) {
    if (!rgb_matrix_indicators_user()) {
        return false;
    }
    if (lamp_test) {
        rgb_matrix_set_color_all(85, 85, 85);
        return true;
    }
    if (highlight) {
        rgb_matrix_set_color_all(30, 30, 30);
        static const uint8_t keys[] = {18, 19, 21, 22, 38, 39, 40, 41, 42, 43, 48, 49, 50, 51, 69};
        rgb_t                c      = hsv_to_rgb((hsv_t){palette[accent][0], palette[accent][1], accent == 5 ? 218 : 255});
        for (unsigned i = 0; i < sizeof keys; i++) {
            rgb_matrix_set_color(keys[i], c.r, c.g, c.b);
        }
    }
    if (host_keyboard_led_state().caps_lock) {
        rgb_matrix_set_color(59, 255, 255, 255);
    }
    if (win_lock && get_highest_layer(default_layer_state) == 0) {
        rgb_matrix_set_color(82, 255, 255, 255);
    }
    uint32_t elapsed = timer_elapsed32(link_at);
    uint8_t  led     = wd.mode == 6 ? 26 : 30 - wd.mode;
    if (wd.mode && wd.state != 2 && elapsed < 120000) {
        bool on = (elapsed / (pairing ? 200 : 500)) % 2 == 0;
        rgb_matrix_set_color(led, 0, on && wd.mode == 6 ? 255 : 0, on && wd.mode != 6 ? 255 : 0);
    }
    if (wd.battery >= 10) {
        low_count = 0;
    } else if (low_count <= 1000) {
        low_count++;
    }
    if (wd.mode && low_count > 1000) {
        rgb_matrix_set_color(led, (timer_read32() / 250) % 2 ? 100 : 0, 0, 0);
    }
    if (battery) {
        for (int i = 1; i <= 10; i++) {
            bool on = i <= wd.battery / 10;
            rgb_matrix_set_color(i, on && wd.battery < 50 ? 255 : 0, on && wd.battery >= 30 ? 255 : 0, 0);
        }
    }
    return true;
}
