// SPDX-License-Identifier: GPL-2.0-or-later
#include QMK_KEYBOARD_H

enum layers {
  _QWERTY,
  _LOWER,
  _RAISE,
  _ADJUST,
  _GAMING,
};

enum unicode_names {
  SE_AA_HIGH,
  SE_AE_HIGH,
  SE_OE_HIGH,
  SE_AA_LOW,
  SE_AE_LOW,
  SE_OE_LOW,
  SC_ALPHA_LOW,
  SC_BETA_LOW,
  SC_GAMMA_LOW,
  SC_DELTA_LOW,
  SC_DELTA_HIGH,
  SC_PART_DER,
  SC_MULT,
};

const uint32_t PROGMEM unicode_map[] = {
  [SE_AA_HIGH] = 0x00C5,
  [SE_AE_HIGH] = 0x00C4,
  [SE_OE_HIGH] = 0x00D6,
  [SE_AA_LOW]  = 0x00E5,
  [SE_AE_LOW]  = 0x00E4,
  [SE_OE_LOW]  = 0x00F6,
  [SC_ALPHA_LOW] = 0x03B1,
  [SC_BETA_LOW] = 0x03B2,
  [SC_GAMMA_LOW] = 0x03B3,
  [SC_DELTA_LOW] = 0x03B4,
  [SC_DELTA_HIGH] = 0x0394,
  [SC_PART_DER] = 0x2202,
  [SC_MULT] = 0x22C5,
};

// these are custom keycodes
// refer to "Defining a New Keycode" in https://beta.docs.qmk.fm/using-qmk/guides/custom_quantum_functions
// With VIA, custom keycodes must start at QK_KB_0 so VIA shows them by name ("customKeycodes" in
// ../via/wulkan_split_via.json, same order). The via keymap #includes this file.
#ifdef VIA_ENABLE
#  define MY_KEYCODES_START QK_KB_0
#else
#  define MY_KEYCODES_START SAFE_RANGE
#endif
enum my_keycodes {
  GAME_ON = MY_KEYCODES_START,
  GAME_OFF,
  MATH_PFX, // Lower+M, then a letter: Greek / math symbol (see math_char)
  GER_PFX,  // Lower+G, then a letter: German letter (see german_char)
  DISP_PFX, // Lower+D, then a key: display control (see display_key)
};

// How long after the prefix key (Lower+M / Lower+G) the next key still counts.
#define PREFIX_TIMEOUT_MS 3000

// // when adding combos don't forget to update COMBO_COUNT in conig.h
// enum combos {
//   CMD_RIGHT,
//   CMD_LEFT,
//   CMD_PLUS,
// };

// const uint16_t PROGMEM cmd_right_combo[] = {KC_LGUI, KC_RGHT, COMBO_END};
// const uint16_t PROGMEM cmd_left_combo[] = {KC_LGUI, KC_LEFT, COMBO_END};
// const uint16_t PROGMEM cmd_plus_combo[] = {KC_LGUI, KC_EQL, COMBO_END};

// combo_t key_combos[COMBO_COUNT] = {
//   [CMD_RIGHT] = COMBO(cmd_right_combo, KC_END),
//   [CMD_LEFT] = COMBO(cmd_left_combo, KC_HOME),
//   [CMD_PLUS] = COMBO(cmd_plus_combo, KC_F1),
// };

#define LOWER  MO(_LOWER)
#define RAISE  MO(_RAISE)

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
/* Qwerty
 * ,-----------------------------------------------------------------------------------.
 * |   1  |   2  |   3  |   4  |   5  |   6  |   7  |   8  |   9  |   0  |  -_  |  =+  |
 * |------+------+------+------+------+-------------+------+------+------+------+------|
 * | Esc  |   Q  |   W  |   E  |   R  |   T  |   Y  |   U  |   I  |   O  |   P  | Bksp |
 * |------+------+------+------+------+-------------+------+------+------+------+------|
 * | Tab  |   A  |   S  |   D  |   F  |   G  |   H  |   J  |   K  |   L  |  ;:  |  '"  |
 * |------+------+------+------+------+------|------+------+------+------+------+------|
 * | Shift|   Z  |   X  |   C  |   V  |   B  |   N  |   M  |   ,  |   .  |  Up  |Enter |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * | Ctrl | GUI  | Alt  |  /?  |Lower |Space |Space |Raise |Shift | Left | Down |Right |
 * `-----------------------------------------------------------------------------------'
 */
[_QWERTY] = LAYOUT_ortho_5x12(
  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,    KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_MINS, KC_EQL,
  KC_ESC,  KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,    KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_BSPC,
  KC_TAB,  KC_A,    KC_S,    KC_D,    KC_F,    KC_G,    KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN, KC_QUOT,
  KC_LSFT, KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,    KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_UP,   KC_ENT,
  KC_LCTL, KC_LGUI, KC_LALT, KC_SLSH, LOWER,   KC_SPC,  KC_SPC,  RAISE,   KC_RSFT, KC_LEFT, KC_DOWN, KC_RGHT
),

/* Lower
 * ,-----------------------------------------------------------------------------------.
 * |  F1  |  F2  |  F3  |  F4  |  F5  |  F6  |  F7  |  F8  |  F9  | F10  | F11  | F12  |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |      |  [{  |  ]}  |  \|  | Del  |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |Displ.|      |German|      |      |      |      |      | `~   |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      |      |  _   |ISO ~ | Math | Prev | Next | Vol+ | Play |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |      |      | Home | Vol+ |  End |
 * `-----------------------------------------------------------------------------------'
 */
[_LOWER] = LAYOUT_ortho_5x12(
    KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,   KC_F6,   KC_F7,      KC_F8,      KC_F9,  KC_F10,  KC_F11,  KC_F12,
  _______, _______, _______, _______, _______, _______, _______,    _______,    KC_LBRC, KC_RBRC, KC_BSLS,  KC_DEL,
  _______, _______, _______, DISP_PFX, _______, GER_PFX, _______,   _______,    _______, _______, _______,  KC_GRV,
  _______, _______, _______, _______, _______, KC_UNDS, S(KC_NUHS), MATH_PFX,   KC_MPRV, KC_MNXT, KC_VOLU, KC_MPLY,
  _______, _______, _______, _______, _______, _______, _______,    _______,    _______, KC_HOME, KC_VOLD,  KC_END
),

/* Raise
 * ,-----------------------------------------------------------------------------------.
 * |      |      |      |      |      |      |      |      |      |  NP/ | NP*  | NP-  |
 * |------+------+------+------+------+-------------+------+------+------+------+------|
 * |      |SLEEP | WAKE |      | REC1 | REC2 |      |      | NP7  | NP8  | NP9  | NP+  |
 * |------+------+------+------+------+-------------+------+------+------+------+------|
 * |      |      | RSTP |      | PLY1 | PLY3 |      |      | NP4  | NP5  | NP6  | NP+  |
 * |------+------+------+------+------+------|------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |      | NP1  | NP2  | NP3  |Enter |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |      | NP0  | NP0  | Del. |Enter |
 * `-----------------------------------------------------------------------------------'
 */
[_RAISE] = LAYOUT_ortho_5x12(
  _______, _______, _______, _______, _______, _______, _______, _______, _______,  KC_PSLS, KC_PAST, KC_PMNS,
  _______, KC_SLEP, KC_WAKE, _______, DM_REC1, DM_REC2, _______, _______,   KC_P7,  KC_P8,   KC_P9,   KC_PPLS,
  _______, _______, DM_RSTP, _______, DM_PLY1, DM_PLY2, _______, _______,   KC_P4,  KC_P5,   KC_P6,   KC_PPLS,
  _______, _______, _______, _______, _______, _______, _______, _______,   KC_P1,  KC_P2,   KC_P3,   KC_PENT,
  _______, _______, _______, _______, _______, _______, _______, _______,   KC_P0,  KC_P0,   KC_PDOT, KC_PENT
),

/* Adjust (Lower + Raise)

 * ,-----------------------------------------------------------------------------------.
 * |      |      |      |      |      |      |      |      |      |      |      |      |
 * |------+------+------+------+------+-------------+------+------+------+------+------|
 * |      |      |WINCMP|      | Boot |      |      |      |      |      |      |      |
 * |------+------+------+------+------+-------------+------+------+------+------+------|
 * |      |      |SPKR* | DISP*|      | Game |HDPH* |      |      | LINUX|      |      |
 * |------+------+------+------+------+------|------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |  MAC |      |      | BRIU |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |      |      |      | BRID |      |
 * `-----------------------------------------------------------------------------------'
 * SPKR* = F13, HDPH* = F14, DISP* = F18: on Windows, ../../windows/KeyboardHelper catches these
 *         and switches the default audio output to Speakers / the USB earbuds (JBL) /
 *         the monitor's speakers (Dell AW3420DW over the display cable).
 */
[_ADJUST] = LAYOUT_ortho_5x12(
  _______, _______, _______,        _______, _______, _______, _______, _______, _______,      _______, _______, _______,
  _______, _______, UC_WINC,        _______,   QK_BOOT, _______, _______, _______, _______,      _______, _______, _______,
  _______, _______, KC_F13,         KC_F18,  _______, GAME_ON, KC_F14,  _______, _______,      UC_LINX, _______, _______,
  KC_RSFT, _______, _______,        _______, _______, _______, _______, UC_MAC, _______,      _______, KC_BRIU, _______,
  _______, _______, _______,        _______, _______, _______, _______, _______, KC_RSFT,      _______, KC_BRID, _______
),

/* Gaming
 * ,-----------------------------------------------------------------------------------.
 * |      |      |      |      |      |      |      |      |      |      |      |  F1  |
 * |------+------+------+------+------+-------------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |      |      |      |      |      |
 * |------+------+------+------+------+-------------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |      |      |      |      |      |
 * |------+------+------+------+------+------|------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |      |      |      |      |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      | Space|      |      |GAMEOF|      |      |      |      |
 * `-----------------------------------------------------------------------------------'
 */
[_GAMING] = LAYOUT_ortho_5x12(
  _______, _______, _______, _______, _______, _______, _______,  _______, _______, _______, _______,   KC_F1,
  _______, _______, _______, _______, _______, _______, _______,  _______, _______, _______, _______, _______,
  _______, _______, _______, _______, _______, _______, _______,  _______, _______, _______, _______, _______,
  _______, _______, _______, _______, _______, _______, _______,  _______, _______, _______, _______, _______,
  _______, _______, _______, _______,  KC_SPC, _______, _______, GAME_OFF, _______, _______, _______, _______
)
};

layer_state_t layer_state_set_user(layer_state_t state) {
  state = update_tri_layer_state(state, _LOWER, _RAISE, _ADJUST);

  // The Raise numpad (KC_P0..KC_P9, KC_PDOT) only types digits while the host's Num Lock is on,
  // and there is no Num Lock key. So when Raise turns on, turn the host's Num Lock on if needed.
  static bool raise_was_on = false;
  bool raise_on = layer_state_cmp(state, _RAISE);
  if (raise_on && !raise_was_on && !host_keyboard_led_state().num_lock) {
    tap_code(KC_NUM_LOCK);
  }
  raise_was_on = raise_on;

  return state;
}

void eeconfig_init_user(void) {
  set_unicode_input_mode(UNICODE_MODE_LINUX);
}

// Pick the unicode input mode automatically from the computer the keyboard is plugged into
// (QMK OS detection, OS_DETECTION_ENABLE in rules.mk): Windows -> WinCompose, Linux -> Linux.
// Runs once per plug-in. Lower+Raise+W / +L still override it until the next plug-in.
bool process_detected_host_os_user(os_variant_t os) {
  uint8_t mode;
  switch (os) {
    case OS_WINDOWS: mode = UNICODE_MODE_WINCOMPOSE; break;
    case OS_LINUX:   mode = UNICODE_MODE_LINUX;      break;
    case OS_MACOS:   mode = UNICODE_MODE_MACOS;      break;
    default:         return true; // unsure: keep the saved mode
  }
  if (get_unicode_input_mode() != mode) {
    set_unicode_input_mode(mode); // saved, so only written when it actually changes
  }
  return true;
}

// Lower+M, then:  a α  b β  g γ  d δ  p ∂  . ⋅      Shift (on either step) gives Α Β Γ Δ
static uint32_t math_char(uint16_t base_keycode, bool shift) {
  switch (base_keycode) {
    case KC_A:   return shift ? 0x0391 : 0x03B1; // Α α
    case KC_B:   return shift ? 0x0392 : 0x03B2; // Β β
    case KC_G:   return shift ? 0x0393 : 0x03B3; // Γ γ
    case KC_D:   return shift ? 0x0394 : 0x03B4; // Δ δ
    case KC_P:   return 0x2202;                  // ∂
    case KC_DOT: return 0x22C5;                  // ⋅ (multiplication dot)
    default:     return 0;
  }
}

// Lower+G, then:  a ä  o ö  u ü  s ß      Lower+Shift+G (or Shift on the letter) gives Ä Ö Ü ẞ
static uint32_t german_char(uint16_t base_keycode, bool shift) {
  switch (base_keycode) {
    case KC_A: return shift ? 0x00C4 : 0x00E4; // Ä ä
    case KC_O: return shift ? 0x00D6 : 0x00F6; // Ö ö
    case KC_U: return shift ? 0x00DC : 0x00FC; // Ü ü
    case KC_S: return shift ? 0x1E9E : 0x00DF; // ẞ ß
    default:   return 0;
  }
}

// Lower+D, then:  Up or =  brightness up   Down or -  brightness down   n  Night light on/off
// The keyboard sends F15 / F16 / F17; on Windows, ../../windows/KeyboardHelper does the work.
// Repeats: after the first display key, more display keys keep working (Up Up Up...) until Lower
// is released, another key is pressed, or PREFIX_TIMEOUT_MS passes without a display key.
static uint16_t display_key(uint16_t base_keycode) {
  switch (base_keycode) {
    case KC_UP:   case KC_EQL:  return KC_F15; // monitor brightness +10%
    case KC_DOWN: case KC_MINS: return KC_F16; // monitor brightness -10%
    case KC_N:                  return KC_F17; // Windows Night light toggle
    default:                    return KC_NO;
  }
}

static uint16_t pending_prefix = 0; // MATH_PFX, GER_PFX, DISP_PFX or 0
static bool     pending_shift  = false;
static bool     display_repeat = false; // Lower+D sequence is in its "repeat" phase
static uint16_t pending_timer  = 0;

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
  // Releasing Lower ends a repeating Lower+D sequence, so arrows / - / = type normally again.
  if (display_repeat && !record->event.pressed && keycode == LOWER) {
    pending_prefix = 0;
    display_repeat = false;
  }

  // Second step of a Lower+M / Lower+G sequence.
  if (pending_prefix && record->event.pressed && keycode != MATH_PFX && keycode != GER_PFX && keycode != DISP_PFX) {
    // Shift and layer keys (e.g. still holding Lower) don't end the sequence.
    if (IS_MODIFIER_KEYCODE(keycode) || IS_QK_MOMENTARY(keycode)) {
      return true;
    }
    uint16_t prefix = pending_prefix;
    pending_prefix  = 0;
    display_repeat  = false;
    if (timer_elapsed(pending_timer) < PREFIX_TIMEOUT_MS) {
      // Look the key up on the base layer, so it doesn't matter whether Lower is still held.
      uint16_t base  = keymap_key_to_keycode(_QWERTY, record->event.key);
      if (prefix == DISP_PFX) {
        uint16_t send = display_key(base);
        if (send != KC_NO) {
          tap_code(send);
          pending_prefix = DISP_PFX; // stay in the display group for the next press
          pending_timer  = timer_read();
          display_repeat = true;
          return false;
        }
        return true; // not a display key: types normally
      }
      bool     shift = pending_shift || (get_mods() & MOD_MASK_SHIFT);
      uint32_t cp    = (prefix == MATH_PFX) ? math_char(base, shift) : german_char(base, shift);
      if (cp) {
        register_unicode(cp);
        return false;
      }
    }
    // Not part of a sequence (or too late): the key types normally.
  }

  switch (keycode) {
    case MATH_PFX:
    case GER_PFX:
    case DISP_PFX:
        if (record->event.pressed) {
            pending_prefix = keycode;
            display_repeat = false;
            pending_shift  = get_mods() & MOD_MASK_SHIFT;
            pending_timer  = timer_read();
        }
        return false;
    case GAME_ON:
        if (record->event.pressed) {
            #ifdef AUDIO_ENABLE
                PLAY_NOTE_ARRAY(tone_plover, false, 0);
            #endif
            layer_off(_RAISE);
            layer_off(_LOWER);
            layer_off(_ADJUST);
            layer_on(_GAMING);
        }
        return false;
        break;
    case GAME_OFF:
        if (record->event.pressed) {
            #ifdef AUDIO_ENABLE
                PLAY_NOTE_ARRAY(tone_plover_gb, false, 0);
            #endif
            layer_off(_GAMING);
        }
        return false;
        break;
    default:
      return true; // Process all other keycodes normally
  }
}
