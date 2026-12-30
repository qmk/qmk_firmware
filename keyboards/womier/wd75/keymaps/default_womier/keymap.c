// SPDX-License-Identifier: GPL-2.0-or-later
#include QMK_KEYBOARD_H

enum wd75_keycodes {
    WD_BATTERY = QK_KB_0,
    WD_BT1,
    WD_BT2,
    WD_BT3,
    WD_RF,
    WD_WIN_LOCK,
    WD_RGB_ON,
    WD_RGB_OFF,
    WD_RGB_TOGGLE,
    WD_EFFECT,
    WD_COLOR,
    WD_BRIGHTER,
    WD_DIMMER,
    WD_FASTER,
    WD_SLOWER,
    WD_HIGHLIGHT,
    WD_ACCENT,
    WD_RECONNECT,
};

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [0] = LAYOUT(
        KC_ESCAPE, KC_F1, KC_F2, KC_F3, KC_F4, KC_F5, KC_F6, KC_F7, KC_F8, KC_F9, KC_F10, KC_F11, KC_F12, KC_INSERT, KC_PAUSE, KC_DELETE,
        KC_GRAVE, KC_1, KC_2, KC_3, KC_4, KC_5, KC_6, KC_7, KC_8, KC_9, KC_0, KC_MINUS, KC_EQUAL, KC_BACKSPACE, KC_HOME,
        KC_TAB, KC_Q, KC_W, KC_E, KC_R, KC_T, KC_Y, KC_U, KC_I, KC_O, KC_P, KC_LEFT_BRACKET, KC_RIGHT_BRACKET, KC_BACKSLASH, KC_PAGE_UP,
        KC_CAPS_LOCK, KC_A, KC_S, KC_D, KC_F, KC_G, KC_H, KC_J, KC_K, KC_L, KC_SEMICOLON, KC_QUOTE, KC_ENTER, KC_PAGE_DOWN,
        KC_LEFT_SHIFT, KC_Z, KC_X, KC_C, KC_V, KC_B, KC_N, KC_M, KC_COMMA, KC_DOT, KC_SLASH, KC_RIGHT_SHIFT, KC_UP, KC_END,
        KC_LEFT_CTRL, KC_LEFT_GUI, KC_LEFT_ALT, KC_SPACE, KC_RIGHT_ALT, MO(1), KC_RIGHT_CTRL, KC_LEFT, KC_DOWN, KC_RIGHT
    ),
    [1] = LAYOUT(
        QK_CLEAR_EEPROM, KC_BRIGHTNESS_DOWN, KC_BRIGHTNESS_UP, KC_CONTROL_PANEL, KC_MY_COMPUTER, KC_WWW_BACK, KC_WWW_SEARCH, KC_MEDIA_PREV_TRACK, KC_MEDIA_PLAY_PAUSE, KC_MEDIA_NEXT_TRACK, KC_AUDIO_MUTE, KC_AUDIO_VOL_DOWN, KC_AUDIO_VOL_UP, _______, _______, WD_RGB_TOGGLE,
        _______, WD_BT1, WD_BT2, WD_BT3, WD_RF, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, WD_RECONNECT, _______, _______, _______, _______, _______, _______, _______, _______, _______, WD_ACCENT, WD_EFFECT, _______,
        _______, _______, _______, _______, _______, _______, WD_HIGHLIGHT, _______, _______, _______, _______, _______, WD_COLOR, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, WD_BRIGHTER, _______,
        _______, WD_WIN_LOCK, _______, WD_BATTERY, _______, _______, _______, WD_SLOWER, WD_DIMMER, WD_FASTER
    ),
    [2] = LAYOUT(
        KC_ESCAPE, KC_BRIGHTNESS_DOWN, KC_BRIGHTNESS_UP, KC_MISSION_CONTROL, KC_F11, KC_LAUNCHPAD, KC_WWW_SEARCH, KC_MEDIA_PREV_TRACK, KC_MEDIA_PLAY_PAUSE, KC_MEDIA_NEXT_TRACK, KC_AUDIO_MUTE, KC_AUDIO_VOL_DOWN, KC_AUDIO_VOL_UP, KC_INSERT, KC_PAUSE, KC_DELETE,
        KC_GRAVE, KC_1, KC_2, KC_3, KC_4, KC_5, KC_6, KC_7, KC_8, KC_9, KC_0, KC_MINUS, KC_EQUAL, KC_BACKSPACE, KC_HOME,
        KC_TAB, KC_Q, KC_W, KC_E, KC_R, KC_T, KC_Y, KC_U, KC_I, KC_O, KC_P, KC_LEFT_BRACKET, KC_RIGHT_BRACKET, KC_BACKSLASH, KC_PAGE_UP,
        KC_CAPS_LOCK, KC_A, KC_S, KC_D, KC_F, KC_G, KC_H, KC_J, KC_K, KC_L, KC_SEMICOLON, KC_QUOTE, KC_ENTER, KC_PAGE_DOWN,
        KC_LEFT_SHIFT, KC_Z, KC_X, KC_C, KC_V, KC_B, KC_N, KC_M, KC_COMMA, KC_DOT, KC_SLASH, KC_RIGHT_SHIFT, KC_UP, KC_END,
        KC_LEFT_CTRL, KC_LEFT_ALT, KC_LEFT_GUI, KC_SPACE, KC_RIGHT_GUI, MO(3), KC_RIGHT_CTRL, KC_LEFT, KC_DOWN, KC_RIGHT
    ),
    [3] = LAYOUT(
        QK_CLEAR_EEPROM, KC_F1, KC_F2, KC_F3, KC_F4, KC_F5, KC_F6, KC_F7, KC_F8, KC_F9, KC_F10, KC_F11, KC_F12, _______, _______, WD_RGB_TOGGLE,
        _______, WD_BT1, WD_BT2, WD_BT3, WD_RF, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, WD_RECONNECT, _______, _______, _______, _______, _______, _______, _______, _______, _______, WD_ACCENT, WD_EFFECT, _______,
        _______, _______, _______, _______, _______, _______, WD_HIGHLIGHT, _______, _______, _______, _______, _______, WD_COLOR, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, WD_BRIGHTER, _______,
        _______, _______, _______, WD_BATTERY, _______, _______, _______, WD_SLOWER, WD_DIMMER, WD_FASTER
    ),
};
// clang-format on
