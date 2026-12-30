/* Copyright 2026 Yatharth Sood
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
#include "haptic.h"
#include "gpio.h"
#include "deferred_exec.h"

enum custom_keycodes {
    /* Layer 1 (Fn): Home = BZ_TOG (buzzer), End = QK_HAPTIC_TOGGLE (solenoid), Caps Lock = KC_LWIN */
    BZ_TOG = QK_USER,
};

static bool buzzer_enabled = true;

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [0] = LAYOUT_all( /* Base layer */
        KC_ESC ,          KC_F1  , KC_F2  , KC_F3  , KC_F4  , KC_F5  , KC_F6  , KC_F7  , KC_F8  , KC_F9  , KC_F10 , KC_F11 , KC_F12 , KC_PSCR, KC_SCRL, KC_PAUS,
        KC_GRV , KC_1   , KC_2   , KC_3   , KC_4   , KC_5   , KC_6   , KC_7   , KC_8   , KC_9   , KC_0   , KC_MINS, KC_EQL , KC_BSPC, KC_INS , KC_HOME, KC_PGUP, KC_NUM,  KC_PSLS, KC_PAST, KC_PMNS,
        KC_TAB , KC_Q   , KC_W   , KC_E   , KC_R   , KC_T   , KC_Y   , KC_U   , KC_I   , KC_O   , KC_P   , KC_LBRC, KC_RBRC, KC_BSLS, KC_DEL , KC_END , KC_PGDN, KC_P7,   KC_P8  , KC_P9  , KC_PPLS, KC_PPLS,
        KC_CAPS, KC_A   , KC_S   , KC_D   , KC_F   , KC_G   , KC_H   , KC_J   , KC_K   , KC_L   , KC_SCLN, KC_QUOT, KC_NUHS, KC_ENT ,                            KC_P4,   KC_P5  , KC_P6  ,
        KC_LSFT, KC_NUBS, KC_Z   , KC_X   , KC_C   , KC_V   , KC_B   , KC_N   , KC_M   , KC_COMM, KC_DOT , KC_SLSH,          KC_RSFT,          KC_UP  ,          KC_P1,   KC_P2  , KC_P3  , KC_PENT,
        KC_LCTL,          KC_LALT,                            KC_SPC ,                                     MO(1),            KC_RCTL, KC_LEFT, KC_DOWN, KC_RGHT, KC_P0,            KC_PDOT
    ),
    [1] = LAYOUT_all( /* Fn layer - media & toggles */
        QK_BOOT,          KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, BZ_TOG,           KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, QK_HAPTIC_TOGGLE, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_LWIN, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,                            KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,          KC_TRNS,          KC_VOLU,          KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS,          KC_TRNS,                            KC_MPLY,                                     KC_TRNS,          KC_TRNS, KC_MPRV, KC_VOLD, KC_MNXT, KC_TRNS,          KC_TRNS
    )
};
// clang-format on

static uint32_t buzzer_off_cb(uint32_t trigger_time, void *cb_arg) {
    gpio_write_pin_low(BUZZER_PIN);
    return 0;
}

void keyboard_post_init_user(void) {
    /* Solenoid firing is handled by QMK's built-in process_haptic() (feedback
     * = KEY_PRESS). HPT_TOG on layer 1 toggles it via haptic_config.enable,
     * which properly gates the core path. Deliberately NOT calling
     * haptic_enable() here so the HPT_TOG state persists across reboots.
     */
    haptic_set_feedback(KEY_PRESS);

    /* Buzzer is our own GPIO code on A10 */
    gpio_set_pin_output(BUZZER_PIN);
    gpio_write_pin_low(BUZZER_PIN);
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (keycode == BZ_TOG) {
        if (record->event.pressed) {
            buzzer_enabled = !buzzer_enabled;
        }
        return false;
    }
    if (record->event.pressed) {
        if (buzzer_enabled) {
            gpio_write_pin_high(BUZZER_PIN);
            defer_exec(BUZZER_BEEP_DURATION_MS, buzzer_off_cb, NULL);
        }
    }
    return true;
}
