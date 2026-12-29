/* Copyright 2020-2027 Sebastiaan Swinkels (C44Supra) & Jack Humbert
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

enum preonic_layers {
    _QWERTY_BASE,
    _QWERTY_SHIFT,
    _COLEMAK_BASE,
    _COLEMAK_SHIFT,
    _NUM,
    _SYM,
    _NAV,
    _ADJUST
};

enum preonic_keycodes {
    JK_GRV = SAFE_RANGE
};

#define QWERTY PDF(_QWERTY_BASE)
#define COLEMAK PDF(_COLEMAK_BASE)
#define C_S_SFT LM(_COLEMAK_SHIFT, MOD_LSFT)
#define Q_S_SFT LM(_QWERTY_SHIFT, MOD_LSFT)
#define P_NUM MO(_NUM)
#define P_SYM MO(_SYM)
#define P_NAV MO(_NAV)

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    /* QWERTY - BASE
    * ,-----------------------------------------------------------------------------------------------------------------------.
    * |    `    |    1    |    2    |    3    |    4    |    5    |    6    |    7    |    8    |    9    |    0    |  Bkspc  |
    * |---------+---------+---------+---------+---------+---------+---------+---------+---------+---------+---------+---------|
    * |   Tab   |    q    |    w    |    e    |    r    |    t    |    y    |    u    |    i    |    o    |    p    |   Del   |
    * |---------+---------+---------+---------+---------+-------------------+---------+---------+---------+---------+---------|
    * |    `    |    a    |    s    |    d    |    f    |    g    |    h    |    j    |    k    |    l    |    ;    |    '    |
    * |---------+---------+---------+---------+---------+---------|---------+---------+---------+---------+---------+---------|
    * |   Esc   |    z    |    x    |    c    |    v    |    b    |    n    |    m    |    ,    |    .    |    /    |  Enter  |
    * |---------+---------+---------+---------+---------+---------+---------+---------+---------+---------+---------+---------|
    * |  MOD *  |  L_GUI  |  L_ALT  |  L_CTL  |   NUM   |  SHIFT  |  Space  |   SYM   |   NAV   |  R_CTL  |  R_ALT  |  R_GUI  |
    * `-----------------------------------------------------------------------------------------------------------------------'
    */
    [_QWERTY_BASE] = LAYOUT_preonic_default(
        KC_GRV,     KC_1,       KC_2,       KC_3,       KC_4,       KC_5,       KC_6,       KC_7,       KC_8,       KC_9,       KC_0,       KC_BSPC,
        KC_TAB,     KC_Q,       KC_W,       KC_E,       KC_R,       KC_T,       KC_Y,       KC_U,       KC_I,       KC_O,       KC_P,       KC_DEL,
        KC_GRV,     KC_A,       KC_S,       KC_D,       KC_F,       KC_G,       KC_H,       KC_J,       KC_K,       KC_L,       KC_SCLN,    KC_QUOT,
        KC_ESC,     KC_Z,       KC_X,       KC_C,       KC_V,       KC_B,       KC_N,       KC_M,       KC_COMM,    KC_DOT,     KC_SLSH,    KC_ENT,
        KC_LSFT,    KC_LGUI,    KC_LALT,    KC_LCTL,    P_NUM,      Q_S_SFT,    KC_SPC,     P_SYM,      P_NAV,      KC_RCTL,    KC_RALT,    KC_RGUI
    ),
    /* QWERTY - SHIFT
    * ,-----------------------------------------------------------------------------------------------------------------------.
    * |    ~    |    !    |    @    |    #    |    $    |    %    |    ^    |    &    |    *    |    (    |    )    |         |
    * |---------+---------+---------+---------+---------+---------+---------+---------+---------+---------+---------+---------|
    * |   Tab   |    Q    |    W    |    E    |    R    |    T    |    Y    |    U    |    I    |    O    |    P    |         |
    * |---------+---------+---------+---------+---------+-------------------+---------+---------+---------+---------+---------|
    * |    ~    |    A    |    S    |    D    |    F    |    G    |    H    |    J    |    K    |    L    |    :    |    `    |
    * |---------+---------+---------+---------+---------+---------|---------+---------+---------+---------+---------+---------|
    * |   Esc   |    Z    |    X    |    C    |    V    |    B    |    N    |    M    |    <    |    >    |    ?    |         |
    * |---------+---------+---------+---------+---------+---------+---------+---------+---------+---------+---------+---------|
    * |         |         |         |         |         |         |         |         |         |         |         |         |
    * `-----------------------------------------------------------------------------------------------------------------------'
    */
    [_QWERTY_SHIFT] = LAYOUT_preonic_default(
        KC_TILD,    S(KC_1),    S(KC_2),    S(KC_3),    S(KC_4),    S(KC_5),    S(KC_6),    S(KC_7),    S(KC_8),    S(KC_9),    S(KC_0),    _______,
        S(KC_TAB),  S(KC_Q),    S(KC_W),    S(KC_E),    S(KC_R),    S(KC_T),    S(KC_Y),    S(KC_U),    S(KC_I),    S(KC_O),    S(KC_P),    _______,
        KC_TILD,    S(KC_A),    S(KC_S),    S(KC_D),    S(KC_F),    S(KC_G),    S(KC_H),    S(KC_J),    S(KC_K),    S(KC_L),    KC_COLN,    JK_GRV,
        S(KC_ESC),  S(KC_Z),    S(KC_X),    S(KC_C),    S(KC_V),    S(KC_B),    S(KC_N),    S(KC_M),    S(KC_DOT),  S(KC_COMM), S(KC_SLSH), _______,
        _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______
    ),
    /* COLEMAK - BASE
    * ,-----------------------------------------------------------------------------------------------------------------------.
    * |    `    |    1    |    2    |    3    |    4    |    5    |    6    |    7    |    8    |    9    |    0    |  Bkspc  |
    * |---------+---------+---------+---------+---------+---------+---------+---------+---------+---------+---------+---------|
    * |   Tab   |    q    |    w    |    f    |    p    |    g    |    j    |    l    |    u    |    y    |    ;    |   Del   |
    * |---------+---------+---------+---------+---------+-------------------+---------+---------+---------+---------+---------|
    * |    -    |    a    |    r    |    s    |    t    |    d    |    h    |    n    |    e    |    i    |    o    |    '    |
    * |---------+---------+---------+---------+---------+---------|---------+---------+---------+---------+---------+---------|
    * |   Esc   |    z    |    x    |    c    |    v    |    b    |    k    |    m    |    ,    |    .    |    /    |  Enter  |
    * |---------+---------+---------+---------+---------+---------+---------+---------+---------+---------+---------+---------|
    * |  MOD *  |  L_GUI  |  L_ALT  |  L_CTL  |   NUM   |  SHIFT  |  Space  |   SYM   |   NAV   |  R_CTL  |  R_ALT  |  R_GUI  |
    * `-----------------------------------------------------------------------------------------------------------------------'
    */
    [_COLEMAK_BASE] = LAYOUT_preonic_default(
        KC_GRV,     KC_1,       KC_2,       KC_3,       KC_4,       KC_5,       KC_6,       KC_7,       KC_8,       KC_9,       KC_0,       KC_BSPC,
        KC_TAB,     KC_Q,       KC_W,       KC_F,       KC_P,       KC_G,       KC_J,       KC_L,       KC_U,       KC_Y,       KC_SCLN,    KC_DEL,
        KC_MINS,    KC_A,       KC_R,       KC_S,       KC_T,       KC_D,       KC_H,       KC_N,       KC_E,       KC_I,       KC_O,       KC_QUOT,
        KC_ESC,     KC_Z,       KC_X,       KC_C,       KC_V,       KC_B,       KC_K,       KC_M,       KC_COMM,    KC_DOT,     KC_SLSH,    KC_ENT,
        KC_LSFT,    KC_LGUI,    KC_LALT,    KC_LCTL,    P_NUM,      C_S_SFT,    KC_SPC,     P_SYM,      P_NAV,      KC_RCTL,    KC_RALT,    KC_RGUI
    ),
    /* COLEMAK - SHIFT
    * ,-----------------------------------------------------------------------------------------------------------------------.
    * |    ~    |    !    |    @    |    #    |    $    |    %    |    ^    |    &    |    *    |    (    |    )    |         |
    * |---------+---------+---------+---------+---------+---------+---------+---------+---------+---------+---------+---------|
    * |   Tab   |    Q    |    W    |    F    |    P    |    G    |    J    |    L    |    U    |    Y    |    :    |         |
    * |---------+---------+---------+---------+---------+-------------------+---------+---------+---------+---------+---------|
    * |    -    |    A    |    R    |    S    |    T    |    D    |    H    |    N    |    E    |    I    |    O    |    `    |
    * |---------+---------+---------+---------+---------+---------|---------+---------+---------+---------+---------+---------|
    * |   Esc   |    Z    |    X    |    C    |    V    |    B    |    K    |    M    |    !    |    @    |    ?    |         |
    * |---------+---------+---------+---------+---------+---------+---------+---------+---------+---------+---------+---------|
    * |         |         |         |         |         |         |         |         |         |         |         |         |
    * `-----------------------------------------------------------------------------------------------------------------------'
    */
    [_COLEMAK_SHIFT] = LAYOUT_preonic_default(
        KC_TILD,    S(KC_1),    S(KC_2),    S(KC_3),    S(KC_4),    S(KC_5),    S(KC_6),    S(KC_7),    S(KC_8),    S(KC_9),    S(KC_0),    _______,
        S(KC_TAB),  S(KC_Q),    S(KC_W),    S(KC_F),    S(KC_P),    S(KC_G),    S(KC_J),    S(KC_L),    S(KC_U),    S(KC_Y),    KC_COLN,    _______,
        S(KC_MINS), S(KC_A),    S(KC_R),    S(KC_S),    S(KC_T),    S(KC_D),    S(KC_H),    S(KC_N),    S(KC_E),    S(KC_I),    S(KC_O),    JK_GRV,
        S(KC_ESC),  S(KC_Z),    S(KC_X),    S(KC_C),    S(KC_V),    S(KC_B),    S(KC_K),    S(KC_M),    KC_EXLM,    KC_AT,      KC_QUES,    _______,
        _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______
    ),
    /* NUM
    * ,-----------------------------------------------------------------------------------------------------------------------.
    * |         |         |         |         |         |         |         |         |         |         |         |         |
    * |---------+---------+---------+---------+---------+---------+---------+---------+---------+---------+---------+---------|
    * |         |         |    7    |    8    |    9    |         |   Del   |   F09   |   F10   |   F11   |   F12   |         |
    * |---------+---------+---------+---------+---------+-------------------+---------+---------+---------+---------+---------|
    * |   Del   |         |    4    |    5    |    6    |         |         |   F05   |   F06   |   F07   |   F08   |         |
    * |---------+---------+---------+---------+---------+---------|---------+---------+---------+---------+---------+---------|
    * |         |    0    |    1    |    2    |    3    |         |         |   F01   |   F02   |   F03   |   F04   |         |
    * |---------+---------+---------+---------+---------+---------+---------+---------+---------+---------+---------+---------|
    * |         |         |         |         |         |         |         |         |         |         |         |         |
    * `-----------------------------------------------------------------------------------------------------------------------'
    */
    [_NUM] = LAYOUT_preonic_default(
        _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______,
        _______,    XXXXXXX,    KC_7,       KC_8,       KC_9,       XXXXXXX,    KC_DEL,     KC_F9,      KC_F10,     KC_F11,     KC_F12,     _______,
        KC_DEL,     XXXXXXX,    KC_4,       KC_5,       KC_6,       XXXXXXX,    XXXXXXX,    KC_F5,      KC_F6,      KC_F7,      KC_F8,      _______,
        _______,    KC_0,       KC_1,       KC_2,       KC_3,       XXXXXXX,    XXXXXXX,    KC_F1,      KC_F2,      KC_F3,      KC_F4,      _______,
        _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______
    ),
    /* SYM
    * ,-----------------------------------------------------------------------------------------------------------------------.
    * |         |         |         |         |         |         |         |         |         |         |         |         |
    * |---------+---------+---------+---------+---------+---------+---------+---------+---------+---------+---------+---------|
    * |         |         |    <    |    $    |    >    |         |         |    [    |    _    |    ]    |         |         |
    * |---------+---------+---------+---------+---------+-------------------+---------+---------+---------+---------+---------|
    * |         |    \    |    (    |    "    |    )    |    #    |    %    |    {    |    =    |    }    |    |    |         |
    * |---------+---------+---------+---------+---------+---------|---------+---------+---------+---------+---------+---------|
    * |         |         |    :    |    *    |    +    |         |         |    &    |    ^    |    ~    |         |         |
    * |---------+---------+---------+---------+---------+---------+---------+---------+---------+---------+---------+---------|
    * |         |         |         |         |         |         |         |         |  Next   |  Vol -  |  Vol +  |  Play   |
    * `-----------------------------------------------------------------------------------------------------------------------'
    */
    [_SYM] = LAYOUT_preonic_default(
        _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______,
        _______,    XXXXXXX,    KC_LT,      KC_DLR,     KC_GT,      XXXXXXX,    XXXXXXX,    KC_LBRC,    KC_UNDS,    KC_RBRC,    XXXXXXX,    _______,
        _______,    KC_BSLS,    KC_LPRN,    KC_DQUO,    KC_RPRN,    KC_HASH,    KC_PERC,    KC_LCBR,    KC_EQL,     KC_RCBR,    KC_PIPE,    _______,
        _______,    XXXXXXX,    KC_COLN,    KC_ASTR,    KC_PLUS,    XXXXXXX,    XXXXXXX,    KC_AMPR,    KC_CIRC,    KC_TILD,    XXXXXXX,    _______,
        _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______,    KC_MNXT,    KC_VOLD,    KC_VOLU,    KC_MPLY
    ),
    /* NAV
    * ,-----------------------------------------------------------------------------------------------------------------------.
    * |         |         |         |         |         |         |         |         |         |         |         |         |
    * |---------+---------+---------+---------+---------+---------+---------+---------+---------+---------+---------+---------|
    * |         |         |         |         |         |         |         |  Home   |  PG Up  |  PG Dn  |   End   |         |
    * |---------+---------+---------+---------+---------+-------------------+---------+---------+---------+---------+---------|
    * |         |         |         |         |         |         |         |    ←    |    ↓    |    ↑    |    →    |         |
    * |---------+---------+---------+---------+---------+---------|---------+---------+---------+---------+---------+---------|
    * |         |         |         |         |         |         |         |         |         |         |         |         |
    * |---------+---------+---------+---------+---------+---------+---------+---------+---------+---------+---------+---------|
    * |         |         |         |         |         |         |         |         |         |         |         |         |
    * `-----------------------------------------------------------------------------------------------------------------------'
    */
    [_NAV] = LAYOUT_preonic_default(
        _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______,
        _______,    _______,    _______,    _______,    _______,    _______,    _______,    KC_HOME,    KC_PGUP,    KC_PGDN,    KC_END,     _______,
        _______,    _______,    _______,    _______,    _______,    _______,    _______,    KC_LEFT,    KC_DOWN,    KC_UP,      KC_RGHT,    _______,
        _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______,
        _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______
    ),
    /* ADJUST
    * ,-----------------------------------------------------------------------------------------------------------------------.
    * |         |         |         |         |         |         |         |         |         |         |         |         |
    * |---------+---------+---------+---------+---------+---------+---------+---------+---------+---------+---------+---------|
    * |         |  Reset  |  Debug  |         |         |         |         |         |         |  Sat +  | Brite + |  Hue +  |
    * |---------+---------+---------+---------+---------+-------------------+---------+---------+---------+---------+---------|
    * |         |         |Music Mod|Audio on |Audio off| AG Norm | Ag Swap | QWERTY  | Colemak | RGB Prev|   RGB   |RGB Next |
    * |---------+---------+---------+---------+---------+---------|---------+---------+---------+---------+---------+---------|
    * |         | Voice - | Voice + |Music on |Music off| Midi On | Midi off|         |         |  Sat -  | Brite - |  Hue -  |
    * |---------+---------+---------+---------+---------+---------+---------+---------+---------+---------+---------+---------|
    * |         |         |         |         |         |         |         |         |         |         |         |         |
    * `-----------------------------------------------------------------------------------------------------------------------'
    */
    [_ADJUST] = LAYOUT_preonic_default(
        _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______,
        _______,    QK_BOOT,    DB_TOGG,    XXXXXXX,    XXXXXXX,    XXXXXXX,    XXXXXXX,    XXXXXXX,    XXXXXXX,    RM_SATU,    RM_VALU,    RM_HUEU,
        _______,    XXXXXXX,    MU_NEXT,    AU_ON,      AU_OFF,     AG_NORM,    AG_SWAP,    QWERTY,     COLEMAK,    RM_PREV,    RM_TOGG,    RM_NEXT,
        _______,    AU_PREV,    AU_NEXT,    MU_ON,      MU_OFF,     MI_ON,      MI_OFF,     XXXXXXX,    XXXXXXX,    RM_SATD,    RM_VALD,    RM_HUED,
        _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______
    )
};

layer_state_t layer_state_set_user(layer_state_t state) {
  return update_tri_layer_state(state, _NUM, _SYM, _ADJUST);
};

bool process_record_user(uint16_t keycode, keyrecord_t *record){
    switch (keycode){
        case JK_GRV:
            if (record->event.pressed){
                del_mods(MOD_MASK_SHIFT);
                del_weak_mods(MOD_MASK_SHIFT);
                send_keyboard_report();
                register_code(KC_GRV);
            } else {
                unregister_code(KC_GRV);
            }
            return false;
            break;
    }

    return true;
};

bool dip_switch_update_user(uint8_t index, bool active) {
    switch (index) {
        case 0:
            if (active) {
                layer_on(_ADJUST);
            } else {
                layer_off(_ADJUST);
            }
            break;
        #ifdef RGB_MATRIX_ENABLE
        case 1:
            if (active) {
                rgb_matrix_enable_noeeprom();
            } else {
                rgb_matrix_disable_noeeprom();
            }
        #endif
    }
    return true;
}

bool music_mask_user(uint16_t keycode) {
  switch (keycode) {
    case P_NUM:
    case P_SYM:
      return false;
    default:
      return true;
  }
}

#ifdef ENCODER_MAP_ENABLE
const uint16_t encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [_QWERTY_BASE] = {
        // Left top to bottom
        ENCODER_CCW_CW(KC_VOLD, KC_VOLU),
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______),

        // Right top to bottom
        ENCODER_CCW_CW(KC_VOLD, KC_VOLU),
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______)
    },
    [_QWERTY_SHIFT] = {
        // Left top to bottom
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______),

        // Right top to bottom
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______)
    },
    [_COLEMAK_BASE] = {
        // Left top to bottom
        ENCODER_CCW_CW(KC_VOLD, KC_VOLU),
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______),

        // Right top to bottom
        ENCODER_CCW_CW(KC_VOLD, KC_VOLU),
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______)
    },
    [_COLEMAK_SHIFT] = {
        // Left top to bottom
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______),

        // Right top to bottom
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______)
    },
    [_NUM] = {
        // Left top to bottom
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______),

        // Right top to bottom
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______)
    },
    [_SYM] = {
        // Left top to bottom
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______),

        // Right top to bottom
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______)
    },
    [_NAV] = {
        // Left top to bottom
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______),

        // Right top to bottom
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______)
    },
    [_ADJUST] = {
        // Left top to bottom
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______),

        // Right top to bottom
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______),
        ENCODER_CCW_CW(_______, _______)
    }
};
#endif
