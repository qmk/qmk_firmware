/* Copyright (C) 2022 jonylee@hfd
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

#include QMK_KEYBOARD_H
#ifdef MULTIMODE_ENABLE
#    include "bt_task.h"
#endif
#include "dynamic_keymap.h"
#include "keymap_introspection.h"
#include "via.h"
#include "bled.h"
#include "lib/lib8tion/lib8tion.h"
#include "usb_main.h"
#include "wwdg.h"

enum _layers {
    WIN_BASE,
    WIN_FN,
    MAC_BASE,
    MAC_FN,
    AND_BASE,
    AND_FN,
    IOS_BASE,
    IOS_FN,

};

#define MAC_TSK C(KC_UP)
#define MAC_SEH G(KC_SPACE)

#define KEY_AND PDF(AND_BASE)  // Fn + Q
#define KEY_WIN PDF(WIN_BASE)  // Fn + W
#define KEY_MAC PDF(MAC_BASE)  // Fn + E
#define KEY_IOS PDF(IOS_BASE)  // Fn + R

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [WIN_BASE] = LAYOUT_82_jis(
        KC_ESC,    KC_F1,     KC_F2,     KC_F3,     KC_F4,     KC_F5,     KC_F6,     KC_F7,     KC_F8,     KC_F9,     KC_F10,    KC_F11,    KC_F12,               KNOB_MODE,
        KC_GRV,    KC_1,      KC_2,      KC_3,      KC_4,      KC_5,      KC_6,      KC_7,      KC_8,      KC_9,      KC_0,      KC_MINS,   KC_EQL,    KC_BSPC,   KC_DEL,
        KC_TAB,    KC_Q,      KC_W,      KC_E,      KC_R,      KC_T,      KC_Y,      KC_U,      KC_I,      KC_O,      KC_P,      KC_LBRC,   KC_RBRC,   KC_BSLS,   KC_END,
        KC_CAPS,   KC_A,      KC_S,      KC_D,      KC_F,      KC_G,      KC_H,      KC_J,      KC_K,      KC_L,      KC_SCLN,   KC_QUOT,   KC_NUHS,   KC_ENT,    KC_PGUP,
        KC_LSFT,              KC_Z,      KC_X,      KC_C,      KC_V,      KC_B,      KC_N,      KC_M,      KC_COMM,   KC_DOT,    KC_SLSH,   KC_RSFT,   KC_UP,     KC_PGDN,
        KC_LCTL,   KC_LWIN,   KC_LALT,                                    KC_SPC,                          KC_RALT,   MO(WIN_FN),KC_RCTL,   KC_LEFT,   KC_DOWN,   KC_RGHT),

    [WIN_FN] = LAYOUT_82_jis(
        EE_CLR,    KC_WHOM,   KC_MAIL,   WIN_TSK,   G(KC_E),   RM_VALD,   RM_VALU,   KC_MPRV,   KC_MPLY,   KC_MNXT,   KC_MUTE,   KC_VOLD,   KC_VOLU,               KNOB_MODE,
        BT_2_4G,   BT_HOST1,  BT_HOST2,  BT_HOST3,  _______,   _______,   _______,   _______,   _______,   _______,   _______,   _______,   _______,   BLED_TOGG,   KC_INS,
        RM_HUEU,   KEY_AND,   KEY_WIN,   KEY_MAC,   KEY_IOS,   _______,   _______,   KC_PSCR,   KC_SCRL,   KC_PAUS,   _______,   _______,   _______,   RM_NEXT,   KC_HOME,
        _______,   _______,  _______,   _______,   _______,   _______,   _______,   _______,   _______,   _______,   _______,   _______,   _______,   _______,   _______,
        _______,             _______,   _______,   _______,   _______,   BT_VOL,    _______,   _______,   _______,   _______,  _______,   _______,  RM_VALU,   _______,
        _______,  GU_TOGG,   _______,                                   _______,                        _______,  _______,   _______,   RM_SPDD,   RM_VALD,   RM_SPDU),

    [MAC_BASE] = LAYOUT_82_jis(
        KC_ESC,    KC_BRID,   KC_BRIU,   KC_MCTL,   G(KC_F3),  RM_VALD,   RM_VALU,   KC_MPRV,   KC_MPLY,   KC_MNXT,   KC_MUTE,   KC_VOLD,   KC_VOLU,              KNOB_MODE,
        KC_GRV,    KC_1,      KC_2,      KC_3,      KC_4,      KC_5,      KC_6,      KC_7,      KC_8,      KC_9,      KC_0,      KC_MINS,   KC_EQL,    KC_BSPC,   KC_DEL,
        KC_TAB,    KC_Q,      KC_W,      KC_E,      KC_R,      KC_T,      KC_Y,      KC_U,      KC_I,      KC_O,      KC_P,      KC_LBRC,   KC_RBRC,   KC_BSLS,   KC_END,
        KC_CAPS,   KC_A,      KC_S,      KC_D,      KC_F,      KC_G,      KC_H,      KC_J,      KC_K,      KC_L,      KC_SCLN,   KC_QUOT,   KC_NUHS,   KC_ENT,    KC_PGUP,
        KC_LSFT,              KC_Z,      KC_X,      KC_C,      KC_V,      KC_B,      KC_N,      KC_M,      KC_COMM,   KC_DOT,    KC_SLSH,   KC_RSFT,   KC_UP,     KC_PGDN,
        KC_LCTL,   KC_LOPT,   KC_LCMD,                                    KC_SPC,                          KC_RCMD,   MO(MAC_FN),KC_RCTL,   KC_LEFT,   KC_DOWN,   KC_RGHT),

    [MAC_FN] = LAYOUT_82_jis(
        EE_CLR,    KC_F1,     KC_F2,     KC_F3,     KC_F4,     KC_F5,     KC_F6,     KC_F7,     KC_F8,     KC_F9,     KC_F10,    KC_F11,    KC_F12,              KNOB_MODE,
        BT_2_4G,   BT_HOST1,  BT_HOST2,  BT_HOST3,  _______,   _______,   _______,   _______,   _______,   _______,   _______,   _______,   _______,   BLED_TOGG,   KC_INS,
        RM_HUEU,   KEY_AND,   KEY_WIN,   KEY_MAC,   KEY_IOS,   _______,   _______,   KC_PSCR,   KC_SCRL,   KC_PAUS,   _______,   _______,   _______,   RM_NEXT,   KC_HOME,
        _______,   _______,  _______,   _______,   _______,   _______,   _______,   _______,   _______,   _______,   _______,   _______,   _______,   _______,   _______,
        _______,             _______,   _______,   _______,   _______,   BT_VOL,    _______,   _______,   _______,   _______,  _______,   _______,  RM_VALU,   _______,
        _______,  KC_NO,     _______,                                   _______,                        _______,  _______,   _______,   RM_SPDD,   RM_VALD,   RM_SPDU),


    [AND_BASE] = LAYOUT_82_jis(
        KC_ESC,    KC_BRID,   KC_BRIU,   A(KC_TAB), KC_WHOM,   RM_VALD,   RM_VALU,   KC_MPRV,   KC_MPLY,   KC_MNXT,   KC_MUTE,   KC_VOLD,   KC_VOLU,              KNOB_MODE,
        KC_GRV,    KC_1,      KC_2,      KC_3,      KC_4,      KC_5,      KC_6,      KC_7,      KC_8,      KC_9,      KC_0,      KC_MINS,   KC_EQL,    KC_BSPC,   KC_DEL,
        KC_TAB,    KC_Q,      KC_W,      KC_E,      KC_R,      KC_T,      KC_Y,      KC_U,      KC_I,      KC_O,      KC_P,      KC_LBRC,   KC_RBRC,   KC_BSLS,   KC_END,
        KC_CAPS,   KC_A,      KC_S,      KC_D,      KC_F,      KC_G,      KC_H,      KC_J,      KC_K,      KC_L,      KC_SCLN,   KC_QUOT,   KC_NUHS,   KC_ENT,    KC_PGUP,
        KC_LSFT,              KC_Z,      KC_X,      KC_C,      KC_V,      KC_B,      KC_N,      KC_M,      KC_COMM,   KC_DOT,    KC_SLSH,   KC_RSFT,   KC_UP,     KC_PGDN,
        KC_LCTL,   KC_LWIN,   KC_LALT,                                    KC_SPC,                          KC_RALT,   MO(AND_FN),KC_RCTL,   KC_LEFT,   KC_DOWN,   KC_RGHT),

    [AND_FN] = LAYOUT_82_jis(
        EE_CLR,    KC_F1,     KC_F2,     KC_F3,     KC_F4,     KC_F5,     KC_F6,     KC_F7,     KC_F8,     KC_F9,     KC_F10,    KC_F11,    KC_F12,               KNOB_MODE,
        BT_2_4G,   BT_HOST1,  BT_HOST2,  BT_HOST3,  _______,   _______,   _______,   _______,   _______,   _______,   _______,   _______,   _______,   BLED_TOGG,   KC_INS,
        RM_HUEU,   KEY_AND,   KEY_WIN,   KEY_MAC,   KEY_IOS,   _______,   _______,   KC_PSCR,   KC_SCRL,   KC_PAUS,   _______,   _______,   _______,   RM_NEXT,   KC_HOME,
        _______,   _______,  _______,   _______,   _______,   _______,   _______,   _______,   _______,   _______,   _______,   _______,   _______,   _______,   _______,
        _______,             _______,   _______,   _______,   _______,   BT_VOL,    _______,   _______,   _______,   _______,  _______,   _______,  RM_VALU,   _______,
        _______,  KC_NO,     _______,                                   _______,                        _______,  _______,   _______,   RM_SPDD,   RM_VALD,   RM_SPDU),

     [IOS_BASE] = LAYOUT_82_jis(
        KC_ESC,    KC_BRID,   KC_BRIU,   KC_NO,     G(KC_H),   RM_VALD,   RM_VALU,   KC_MPRV,   KC_MPLY,   KC_MNXT,   KC_MUTE,   KC_VOLD,   KC_VOLU,              KNOB_MODE,
        KC_GRV,    KC_1,      KC_2,      KC_3,      KC_4,      KC_5,      KC_6,      KC_7,      KC_8,      KC_9,      KC_0,      KC_MINS,   KC_EQL,    KC_BSPC,   KC_DEL,
        KC_TAB,    KC_Q,      KC_W,      KC_E,      KC_R,      KC_T,      KC_Y,      KC_U,      KC_I,      KC_O,      KC_P,      KC_LBRC,   KC_RBRC,   KC_BSLS,   KC_END,
        KC_CAPS,   KC_A,      KC_S,      KC_D,      KC_F,      KC_G,      KC_H,      KC_J,      KC_K,      KC_L,      KC_SCLN,   KC_QUOT,   KC_NUHS,   KC_ENT,    KC_PGUP,
        KC_LSFT,              KC_Z,      KC_X,      KC_C,      KC_V,      KC_B,      KC_N,      KC_M,      KC_COMM,   KC_DOT,    KC_SLSH,   KC_RSFT,   KC_UP,     KC_PGDN,
        KC_LCTL,   KC_LWIN,   KC_LALT,                                    KC_SPC,                          KC_RALT,   MO(IOS_FN),KC_RCTL,   KC_LEFT,   KC_DOWN,   KC_RGHT),

    [IOS_FN] = LAYOUT_82_jis(
        EE_CLR,    KC_F1,     KC_F2,     KC_F3,     KC_F4,     KC_F5,     KC_F6,     KC_F7,     KC_F8,     KC_F9,     KC_F10,    KC_F11,    KC_F12,               KNOB_MODE,
        BT_2_4G,   BT_HOST1,  BT_HOST2,  BT_HOST3,  _______,   _______,   _______,   _______,   _______,   _______,   _______,   _______,   _______,   BLED_TOGG,   KC_INS,
        RM_HUEU,   KEY_AND,   KEY_WIN,   KEY_MAC,   KEY_IOS,   _______,   _______,   KC_PSCR,   KC_SCRL,   KC_PAUS,   _______,   _______,   _______,   RM_NEXT,   KC_HOME,
        _______,   _______,  _______,   _______,   _______,   _______,   _______,   _______,   _______,   _______,   _______,   _______,   _______,   _______,   _______,
        _______,             _______,   _______,   _______,   _______,   BT_VOL,    _______,   _______,   _______,   _______,  _______,   _______,  RM_VALU,   _______,
        _______,  KC_NO,    _______,                                   _______,                        _______,  _______,   _______,   RM_SPDD,   RM_VALD,   RM_SPDU),






};

#if defined(ENCODER_MAP_ENABLE)
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [WIN_BASE] = {ENCODER_CCW_CW(KC_VOLD, KC_VOLU)},
    [WIN_FN]   = {ENCODER_CCW_CW(_______, _______)},

    [MAC_BASE] = {ENCODER_CCW_CW(KC_VOLD, KC_VOLU)},
    [MAC_FN]   = {ENCODER_CCW_CW(_______, _______)},

    [AND_BASE] = {ENCODER_CCW_CW(KC_VOLD, KC_VOLU)},
    [AND_FN]   = {ENCODER_CCW_CW(_______, _______)},

    [IOS_BASE] = {ENCODER_CCW_CW(KC_VOLD, KC_VOLU)},
    [IOS_FN]   = {ENCODER_CCW_CW(_______, _______)},
};
#endif // ENCODER_MAP_ENABLE
// clang-format on

#define MODE_ROW 3
#define MODE_COLUMN 18

// uint8_t sled_mode_before_charge = SLED_MODE_VOL;
bool no_indicator_under_srgb = false;

#if defined(VIA_ENABLE) && defined(ENCODER_MAP_ENABLE)
// 旧四层 VIA 的旋钮数据正好落在新第 4 层开头。只迁移这种布局，保留已有改键。
void via_init_kb(void) {
    if (!via_eeprom_is_valid() || dynamic_keymap_get_keycode(AND_BASE, 0, 0) != KC_VOLU) {
        return;
    }

    // 旧旋钮依次为两组音量加、音量减、透明、透明，其余新增键位应为空。
    static const uint16_t old_encoder[] = {KC_VOLU, KC_VOLD, KC_TRNS, KC_TRNS,
                                           KC_VOLU, KC_VOLD, KC_TRNS, KC_TRNS};
    for (uint8_t layer = AND_BASE; layer <= IOS_FN; layer++) {
        for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
            for (uint8_t col = 0; col < MATRIX_COLS; col++) {
                uint16_t expected = (layer == AND_BASE && row == 0 && col < ARRAY_SIZE(old_encoder)) ? old_encoder[col] : KC_NO;
                if (dynamic_keymap_get_keycode(layer, row, col) != expected) {
                    return;
                }
            }
        }
    }

    // Windows 和 Mac 仅补上原来透明的 Fn + Q/W/E/R。
    for (uint8_t layer = WIN_FN; layer <= MAC_FN; layer += 2) {
        for (uint8_t col = 1; col <= 4; col++) {
            if (dynamic_keymap_get_keycode(layer, 2, col) == KC_TRNS) {
                dynamic_keymap_set_keycode(layer, 2, col, keycode_at_keymap_location_raw(layer, 2, col));
            }
        }
    }

    for (uint8_t layer = WIN_BASE; layer <= IOS_FN; layer++) {
        for (uint8_t cw = 0; cw < 2; cw++) {
            if (dynamic_keymap_get_encoder(layer, 0, cw) == KC_NO) {
                dynamic_keymap_set_encoder(layer, 0, cw, keycode_at_encodermap_location_raw(layer, 0, cw));
            }
        }
    }

    // 只写入新增加的 Android 和 iOS 四层，正常八层键盘下次开机直接跳过。
    for (uint8_t layer = AND_BASE; layer <= IOS_FN; layer++) {
        for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
            for (uint8_t col = 0; col < MATRIX_COLS; col++) {
                dynamic_keymap_set_keycode(layer, row, col, keycode_at_keymap_location_raw(layer, row, col));
            }
        }
    }
}
#endif


//关闭灯效
static void step_main_backlight(void) {
    if (no_indicator_under_srgb) {
        return;
    }

    if (dev_info.rgb_test_en) {
        dev_info.rgb_test_en = false;
        eeconfig_update_user(dev_info.raw);
        return;
    }

    if (!rgb_matrix_is_enabled() ||
        rgb_matrix_get_flags() == LED_FLAG_NONE) {
        rgb_matrix_enable();
        rgb_matrix_set_flags(LED_FLAG_ALL);
        rgb_matrix_mode(RGB_MATRIX_SOLID_COLOR);
        return;
    }

    uint8_t current_mode = rgb_matrix_get_mode();

    if (current_mode == RGB_MATRIX_MULTISPLASH) {
        rgb_matrix_set_flags(LED_FLAG_NONE);
    } else if (current_mode > RGB_MATRIX_MULTISPLASH) {
        rgb_matrix_mode(RGB_MATRIX_SOLID_COLOR);
    } else {
        rgb_matrix_step();
    }
}

static uint8_t  single_blink_index = NO_LED;
static uint32_t single_blink_time;
static bool knob_led_enabled = true;

static uint32_t knob_press_time;
static bool knob_pressed;
static bool knob_long_handled;

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
        if (keycode == KNOB_MODE) {
        if (record->event.pressed) {
            knob_press_time = timer_read32();
            knob_pressed = true;
            knob_long_handled = false;
        } else if (knob_pressed) {
            knob_pressed = false;
            if (!knob_long_handled) {
                if (mode == MODE_WORKING) {
                    tap_code(KC_MUTE);
                } else {
                    step_main_backlight();
                }
            }
        }
        return false;
    }

    if (mode == MODE_GAMING && IS_ENCODEREVENT(record->event) &&
        (keycode == KC_VOLU || keycode == KC_VOLD)) {
        if (record->event.pressed) {
            if (keycode == KC_VOLU) {
                rgb_matrix_increase_val();
            } else {
                rgb_matrix_decrease_val();
            }
        }
        return false;
    }
    switch (keycode) {
        case BLED_TOGG:
        if (record->event.pressed) {
            knob_led_enabled = !knob_led_enabled;
        }
        return false;
        case KEY_WIN:
        case KEY_AND:
        case KEY_MAC:
        case KEY_IOS:
            if (record->event.pressed) {
                if (keycode != KEY_WIN && keymap_config.no_gui) {
                    keymap_config.no_gui = false;
                    eeconfig_update_keymap(&keymap_config);
                }

                switch (keycode) {

                    case KEY_AND: single_blink_index = LED_Q_INDEX; break;
                    case KEY_WIN: single_blink_index = LED_W_INDEX; break;
                    case KEY_MAC: single_blink_index = LED_E_INDEX; break;
                    case KEY_IOS: single_blink_index = LED_R_INDEX; break;
                }
                single_blink_time = timer_read32();
            }
            return true;

        case MO(WIN_FN):
        case MO(MAC_FN):
        case MO(AND_FN):
        case MO(IOS_FN):
        case GU_TOGG:
            return true;
    }

#ifdef MULTIMODE_ENABLE
    if (!bt_process_record(keycode, record)) {
        return false;
    }
#endif

    switch (keycode) {
    case RM_NEXT:
    if (record->event.pressed) {
        step_main_backlight();
    }
    return false;
        case SLED_MOD:
        case BLED_MOD: {
            if (record->event.pressed) {
                if (keycode == SLED_MOD) {
                    dev_info.sled_mode = (dev_info.sled_mode + 1) % SLED_MODE_COUNT;
                } else {
                    dev_info.bled_mode = (dev_info.bled_mode + 1) % BLED_MODE_COUNT;
                }
                eeconfig_update_user(dev_info.raw);
            }
            return false;
        }

        case SLED_VAI:
        case BLED_VAI: {
            if (record->event.pressed) {
                if (keycode == SLED_VAI) {
                    if (bled_info.sled_val == RGB_MATRIX_MAXIMUM_BRIGHTNESS) {
                        bled_info.sled_val = 0;
                    } else {
                        bled_info.sled_val = qadd8(bled_info.sled_val, RGB_MATRIX_VAL_STEP);
                    }
                } else {
                    if (bled_info.bled_val == RGB_MATRIX_MAXIMUM_BRIGHTNESS) {
                        bled_info.bled_val = 0;
                    } else {
                        bled_info.bled_val = qadd8(bled_info.bled_val, RGB_MATRIX_VAL_STEP);
                    }
                }
                eeconfig_update_kb(bled_info.raw);
            }
            return false;
        }

        case SLED_SPI:
        case BLED_SPI: {
            if (record->event.pressed) {
                if (keycode == SLED_SPI) {
                    if (bled_info.sled_speed == UINT8_MAX) {
                        bled_info.sled_speed = 0;
                    } else {
                        bled_info.sled_speed = qadd8(bled_info.sled_speed, RGB_MATRIX_SPD_STEP);
                    }
                } else {
                    if (bled_info.bled_speed == UINT8_MAX) {
                        bled_info.bled_speed = 0;
                    } else {
                        bled_info.bled_speed = qadd8(bled_info.bled_speed, RGB_MATRIX_SPD_STEP);
                    }
                }
                eeconfig_update_kb(bled_info.raw);
            }
            return false;
        }

        case SLED_HUI:
        case BLED_HUI: {
            if (record->event.pressed) {
                if (keycode == SLED_HUI) {
                    dev_info.sled_color = (dev_info.sled_color == COLOR_WHITE) ? COLOR_RAINBOW : (dev_info.sled_color + 1);
                } else {
                    dev_info.bled_color = (dev_info.bled_color == COLOR_WHITE) ? COLOR_RED : (dev_info.bled_color + 1);
                }
                eeconfig_update_user(dev_info.raw);
            }
            return false;
        }

        case WIN_TSK: {
            if (record->event.pressed) {
                if (dev_info.devs == DEVS_USB) {
                    register_code(KC_LWIN);
                    register_code(KC_TAB);
                } else {
                    bts_process_keys(KC_LWIN, 1, dev_info.devs, 0, KEY_NUM);
                    bts_process_keys(KC_TAB, 1, dev_info.devs, 0, KEY_NUM);
                }
            } else {
                if (dev_info.devs == DEVS_USB) {
                    unregister_code(KC_TAB);
                    unregister_code(KC_LWIN);
                } else {
                    bts_process_keys(KC_TAB, 0, dev_info.devs, 0, KEY_NUM);
                    bts_process_keys(KC_LWIN, 0, dev_info.devs, 0, KEY_NUM);
                }
            }
            return false;
        }

        case RM_HUEU:
        case RM_HUED:
        case RM_VALU:
        case RM_VALD:
        case RM_SPDU:
        case RM_SPDD:
        case RM_SATU:
        case RM_SATD:
            if (no_indicator_under_srgb) {
                return false;
            }
            break;

        default:
            break;
    }

    return true;
}

void keyboard_post_init_user(void) {
    if (keymap_config.no_gui) {
        keymap_config.no_gui = 0;
        eeconfig_update_keymap(&keymap_config);
        // sled_mode_before_charge = SLED_MODE_VOL;
    }

    bled_init();
    mode = dev_info.gaming_mode ? MODE_GAMING : MODE_WORKING;
}

void eeconfig_init_user(void) {
    bled_eeconfig_init();
    mode = MODE_WORKING;
    dev_info.gaming_mode = 0;

    keymap_config.nkro = 1;
    eeconfig_update_keymap(&keymap_config);
}

bool rgb_matrix_indicators_user(void) {
    if (!rgb_matrix_get_flags() || backlight_sleep_flag) {
        if (!dev_info.rgb_test_en) {
            for (uint8_t i = 0; i < KEYBOARD_MAIN_LED_NUM; i++) {
                rgb_matrix_set_color(i, 0, 0, 0);
            }
        }
    }

    return true;
}

bool show_chrg      = false;
bool show_chrg_full = false;

bool rgb_matrix_indicators_advanced_user(uint8_t led_min, uint8_t led_max) {
    // if (!backlight_sleep_flag) {
    // if (!backlight_sleep_flag && rgb_matrix_get_flags()) {
    if (!backlight_sleep_flag && knob_led_enabled) {
    bled_task();
    } else {
        rgb_matrix_set_color(82, RGB_OFF);
        rgb_matrix_set_color(83, RGB_OFF);
    }

#ifdef MULTIMODE_ENABLE
    if (!bt_indicators_advanced(led_min, led_max)) {
        return false;
    }
#endif
    // 红灯亮 500 ms、灭 500 ms，满 3 秒后直接恢复原灯效。
    if (single_blink_index != NO_LED) {
        uint32_t elapsed = timer_elapsed32(single_blink_time);
        if (elapsed >= 3000) {
            single_blink_index = NO_LED;
        } else if (elapsed % 1000 < 500) {
            rgb_matrix_set_color(single_blink_index, RGB_RED);
        } else {
            rgb_matrix_set_color(single_blink_index, RGB_OFF);
        }
    }

    if (backlight_sleep_flag) {
        rgb_matrix_set_color_all(0, 0, 0);
    }

    return true;
}

bool led_update_user(led_t led_state) {
    return !backlight_sleep_flag;
}
#ifdef WWDG_ENABLE
extern void wb32_wwdg_start(void);
extern void wb32_wwdg_stop(void);

void suspend_power_down_user(void) {
    wb32_wwdg_stop();
}

void suspend_wakeup_init_user(void) {
    wb32_wwdg_start();
}
#endif

void housekeeping_task_user(void) {
    if (knob_pressed && !knob_long_handled &&
    timer_elapsed32(knob_press_time) >= 3000) {
    knob_long_handled = true;
    mode = (mode == MODE_WORKING) ? MODE_GAMING : MODE_WORKING;
    dev_info.gaming_mode = (mode == MODE_GAMING);
    eeconfig_update_user(dev_info.raw);
    }
#ifdef MULTIMODE_ENABLE
    extern void housekeeping_task_bt(void);
    housekeeping_task_bt();
#endif

#ifdef USB_SUSPEND_CHECK_ENABLE
    static uint32_t usb_suspend_timer = 0;
    static uint32_t usb_suspend       = false;

    if (dev_info.devs == DEVS_USB) {
        if (usb_suspend) {
            bool wakeup = false;
            for (uint8_t r = 0; r < MATRIX_ROWS; r++) {
                if (matrix_get_row(r)) {
                    wakeup = true;
                    break;
                }
            }
            if (wakeup) {
                // usbWakeupHost(&USB_DRIVER);
                // restart_usb_driver(&USB_DRIVER);
                usb_suspend       = false;
                usb_suspend_timer = 0;
#    ifdef RGB_MATRIX_SHUTDOWN_PIN
                gpio_write_pin_high(RGB_MATRIX_SHUTDOWN_PIN);
#    endif
                rgb_matrix_init();
            }
        }

        if ((USB_DRIVER.state != USB_ACTIVE) || (USB_DRIVER.state == USB_SUSPENDED)) {
            if (!usb_suspend_timer) {
                usb_suspend_timer = timer_read32();
            } else if (timer_elapsed32(usb_suspend_timer) > 10000) {
                if (!usb_suspend) {
                    usb_suspend = true;
#    ifdef RGB_MATRIX_SHUTDOWN_PIN
                    gpio_write_pin_low(RGB_MATRIX_SHUTDOWN_PIN);
#    endif
                }

                usb_suspend_timer = 0;
            }
        } else {
            if (usb_suspend) {
                usb_suspend_timer = 0;
                usb_suspend       = false;

#    ifdef RGB_MATRIX_SHUTDOWN_PIN
                gpio_write_pin_high(RGB_MATRIX_SHUTDOWN_PIN);
#    endif
                rgb_matrix_init();
            }
        }
    } else {
        if (usb_suspend) {
            usb_suspend_timer = 0;
            usb_suspend       = false;
#    ifdef RGB_MATRIX_SHUTDOWN_PIN
            gpio_write_pin_high(RGB_MATRIX_SHUTDOWN_PIN);
#    endif
            rgb_matrix_init();
        }
    }
#endif

    static uint32_t chrg_check_time = 0;
    extern void     Charge_Chat(void);
    if (timer_elapsed32(chrg_check_time) >= 2) {
        chrg_check_time = timer_read32();
        Charge_Chat();
    }
}

void matrix_scan_user(void) {
#ifdef MULTIMODE_ENABLE
    bt_task();
#endif
}

void matrix_init_user(void) {
#ifdef RGB_MATRIX_SHUTDOWN_PIN
    gpio_set_pin_output_push_pull(RGB_MATRIX_SHUTDOWN_PIN);
    gpio_write_pin_low(RGB_MATRIX_SHUTDOWN_PIN);
    wait_ms(10);
    gpio_write_pin_high(RGB_MATRIX_SHUTDOWN_PIN);
#endif

#ifdef MULTIMODE_ENABLE
    bt_init();
    led_config_all();
#endif
}

#if defined(MM_CABLE_PIN) && defined(MM_CHARGE_PIN)
static uint8_t  rChr_ChkBuf  = 0;
static uint8_t  rChr_OldBuf  = 0;
static uint16_t rChr_Cnt     = 0;
static uint8_t  f_ChargeOn   = 0;
static uint8_t  f_ChargeFull = 0;

#    define CHR_DEBOUNCE 25

void Charge_Chat(void) {
    uint8_t i = 0;

    if (USBLINK_Status == 0) i |= 0x01;
    if (CHARGE_Status == 1) i |= 0x02;
    // if ((USBLINK_Status == 0) && ((CHARGE_Status == 0) || (CHARGE_Status == 1))) i |= 0x01;
    // if ((USBLINK_Status == 0) && (CHARGE_Status == 1 || bts_info.bt_info.pvol >= 100)) i |= 0x02;
    // if (USBLINK_Status == 0 && CHARGE_Status == 0) i |= 0x01;
    // if ((USBLINK_Status == 0) && (CHARGE_Status == 1 || bts_info.bt_info.pvol >= 100)) i |= 0x02;

    if (rChr_ChkBuf != i) {
        rChr_Cnt    = CHR_DEBOUNCE;
        rChr_ChkBuf = i;
    } else {
        if (rChr_Cnt != 0) {
            rChr_Cnt--;
            if (rChr_Cnt == 0) {
                i = rChr_ChkBuf ^ rChr_OldBuf;

                if (i != 0) {
                    rChr_OldBuf = rChr_ChkBuf;

                    if (i & 0x3) {
                        f_ChargeOn   = (rChr_ChkBuf & 0x01) ? 1 : 0;
                        f_ChargeFull = (rChr_ChkBuf & 0x02) ? 1 : 0;
                    }
                }
            }
        }
    }
}

bool is_charging(void) {
    return f_ChargeOn;
}

bool is_fully_charged(void) {
    return f_ChargeFull;
}
#endif
