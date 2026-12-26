// Copyright 2026 Igor Klochko
// SPDX-License-Identifier: GPL-2.0-or-later
// The default keymap plus the stock firmware's DIP switch functions:
//   switches 1-3: position of the Fn key (number 0-7, switch 1 is the lowest bit)
//   switch 4:     on = at most 6 keys at once, off = N-key rollover
#include QMK_KEYBOARD_H
#include "keymap_introspection.h"

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [0] = LAYOUT_tkl_ansi(
        KC_ESC, KC_F1, KC_F2, KC_F3, KC_F4, KC_F5, KC_F6, KC_F7, KC_F8, KC_F9, KC_F10, KC_F11, KC_F12, KC_PSCR, KC_SCRL, KC_PAUS,
        KC_GRV, KC_1, KC_2, KC_3, KC_4, KC_5, KC_6, KC_7, KC_8, KC_9, KC_0, KC_MINS, KC_EQL, KC_BSPC, KC_INS, KC_HOME, KC_PGUP,
        KC_TAB, KC_Q, KC_W, KC_E, KC_R, KC_T, KC_Y, KC_U, KC_I, KC_O, KC_P, KC_LBRC, KC_RBRC, KC_BSLS, KC_DEL, KC_END, KC_PGDN,
        KC_CAPS, KC_A, KC_S, KC_D, KC_F, KC_G, KC_H, KC_J, KC_K, KC_L, KC_SCLN, KC_QUOT, KC_ENT,
        KC_LSFT, KC_Z, KC_X, KC_C, KC_V, KC_B, KC_N, KC_M, KC_COMM, KC_DOT, KC_SLSH, KC_RSFT, KC_UP,
        KC_LCTL, KC_LGUI, KC_LALT, KC_SPC, KC_RALT, KC_RGUI, MO(1), KC_RCTL, KC_LEFT, KC_DOWN, KC_RGHT
    ),
    // Fn: Esc = bootloader, N = toggle NKRO, F9-F11 = media, Up/Down/Del = volume
    [1] = LAYOUT_tkl_ansi(
        QK_BOOT, _______, _______, _______, _______, _______, _______, _______, _______, KC_MPRV, KC_MPLY, KC_MNXT, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, KC_MUTE, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, NK_TOGG, _______, _______, _______, _______, _______, KC_VOLU,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, KC_VOLD, _______
    )
};

#define FN_ROW 4
#define FN_COL 7
#define NO_FN 7

// Where Fn goes for each setting of switches 1-3; its own place then becomes Menu.
static const keypos_t fn_positions[NO_FN] = {
    {.row = FN_ROW, .col = FN_COL}, // its normal place
    {.row = 6, .col = 6},           // Right Ctrl
    {.row = 7, .col = 11},          // Right Win
    {.row = 6, .col = 11},          // Right Alt
    {.row = 4, .col = 11},          // Left Alt
    {.row = 2, .col = 11},          // Left Win
    {.row = 3, .col = 11},          // Left Ctrl
};

static uint8_t fn_setting;

bool dip_switch_update_mask_user(uint32_t state) {
    // Release everything first: a held key may be about to change its meaning.
    clear_keyboard();
    layer_clear();
    fn_setting         = state & 7;
    keymap_config.nkro = !(state & 8);
    // Magic keycodes such as NK_TOGG reload the saved settings first, so save this one too.
    eeconfig_update_keymap(&keymap_config);
    return true;
}

uint16_t keymap_key_to_keycode(uint8_t layer, keypos_t key) {
    if (key.row >= MATRIX_ROWS || key.col >= MATRIX_COLS) {
        return KC_NO;
    }
    if (layer == 0 && fn_setting != 0) {
        if (key.row == FN_ROW && key.col == FN_COL) {
            return KC_APP;
        }
        if (fn_setting != NO_FN && key.row == fn_positions[fn_setting].row && key.col == fn_positions[fn_setting].col) {
            return keycode_at_keymap_location(0, FN_ROW, FN_COL);
        }
    }
    return keycode_at_keymap_location(layer, key.row, key.col);
}
