// Copyright 2022-2026 Leon Anavi <leon@anavi.org>
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H

enum layer_names {
    _BASE
};

/* The rotary encoder push button is wired to GP4 (XIAO D9), outside the 3x3 matrix */
#define ENCODER_PUSH_PIN         GP4
#define ENCODER_PUSH_DEBOUNCE_MS 5

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [_BASE] = LAYOUT_mp10(
        KC_7, KC_8, KC_9,
        KC_4, KC_5, KC_6,
        KC_1, KC_2, KC_3
    )
};

#ifdef ENCODER_MAP_ENABLE
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [_BASE] = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU) },
};
#endif

void keyboard_post_init_user(void) {
    gpio_set_pin_input_high(ENCODER_PUSH_PIN);
#ifdef RGBLIGHT_ENABLE
    rgblight_enable_noeeprom();
    rgblight_mode_noeeprom(RGBLIGHT_MODE_RAINBOW_MOOD);
#endif
#ifdef BACKLIGHT_ENABLE
    backlight_enable();
#endif
}

void matrix_scan_user(void) {
    static bool     pressed = false;
    static uint16_t last    = 0;

    bool down = !gpio_read_pin(ENCODER_PUSH_PIN);
    if (down != pressed && timer_elapsed(last) >= ENCODER_PUSH_DEBOUNCE_MS) {
        last    = timer_read();
        pressed = down;
        if (pressed) {
            tap_code(KC_MUTE);
        }
    }
}
