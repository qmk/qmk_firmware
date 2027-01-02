// Copyright 2026 Mansur Akhmadi (@mansur-akhmadi)
// SPDX-License-Identifier: GPL-2.0-or-later

#include "keyboard_report_util.hpp"
#include "keycode.h"
#include "test_common.hpp"
#include "test_fixture.hpp"
#include "test_keymap_key.hpp"

using ::testing::_;
using ::testing::AnyNumber;
using ::testing::InSequence;

class KeyOverrideTapHold : public TestFixture {};

// Tapping a mod-tap key sends its tap keycode, which triggers the override.
TEST_F(KeyOverrideTapHold, tapped_mod_tap_key_triggers_override) {
    TestDriver driver;
    KeymapKey  key_shift(0, 0, 0, KC_LSFT);
    KeymapKey  key_mod_tap(0, 1, 0, RCTL_T(KC_BSPC));
    set_keymap({key_shift, key_mod_tap});

    EXPECT_REPORT(driver, (KC_LSFT));
    key_shift.press();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    EXPECT_EMPTY_REPORT(driver).Times(AnyNumber());
    EXPECT_REPORT(driver, (KC_DEL));
    EXPECT_REPORT(driver, (KC_LSFT));
    tap_key(key_mod_tap);
    VERIFY_AND_CLEAR(driver);

    EXPECT_EMPTY_REPORT(driver);
    key_shift.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);
}

// Same with a layer-tap key and Shift from a held mod-tap key.
TEST_F(KeyOverrideTapHold, tapped_layer_tap_key_with_held_mod_tap_shift_triggers_override) {
    TestDriver driver;
    KeymapKey  key_mod_tap_shift(0, 0, 0, LSFT_T(KC_A));
    KeymapKey  key_layer_tap(0, 1, 0, LT(1, KC_BSPC));
    set_keymap({key_mod_tap_shift, key_layer_tap});

    EXPECT_REPORT(driver, (KC_LSFT));
    key_mod_tap_shift.press();
    idle_for(TAPPING_TERM + 1);
    VERIFY_AND_CLEAR(driver);

    EXPECT_EMPTY_REPORT(driver).Times(AnyNumber());
    EXPECT_REPORT(driver, (KC_DEL));
    EXPECT_REPORT(driver, (KC_LSFT));
    tap_key(key_layer_tap);
    VERIFY_AND_CLEAR(driver);

    EXPECT_EMPTY_REPORT(driver);
    key_mod_tap_shift.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);
}

// Holding a layer-tap key does not send its tap keycode, so there is nothing to override.
TEST_F(KeyOverrideTapHold, held_layer_tap_key_does_not_trigger_override) {
    TestDriver driver;
    KeymapKey  key_shift(0, 0, 0, KC_LSFT);
    KeymapKey  key_layer_tap(0, 1, 0, LT(1, KC_BSPC));
    set_keymap({key_shift, key_layer_tap});

    EXPECT_REPORT(driver, (KC_LSFT));
    key_shift.press();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    EXPECT_NO_REPORT(driver);
    key_layer_tap.press();
    idle_for(TAPPING_TERM + 1);
    EXPECT_TRUE(layer_state_is(1));
    key_layer_tap.release();
    run_one_scan_loop();
    EXPECT_FALSE(layer_state_is(1));
    VERIFY_AND_CLEAR(driver);

    EXPECT_EMPTY_REPORT(driver);
    key_shift.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);
}

// Pressing Shift while the tap keycode is held (tap, then press and hold) activates the override after the repeat
// delay. Releasing Shift first registers the tap keycode again, and releasing the key clears it.
TEST_F(KeyOverrideTapHold, shift_pressed_and_released_while_tap_keycode_is_held) {
    TestDriver driver;
    InSequence s;
    KeymapKey  key_shift(0, 0, 0, KC_LSFT);
    KeymapKey  key_mod_tap(0, 1, 0, RCTL_T(KC_BSPC));
    set_keymap({key_shift, key_mod_tap});

    EXPECT_REPORT(driver, (KC_BSPC));
    EXPECT_EMPTY_REPORT(driver);
    EXPECT_REPORT(driver, (KC_BSPC));
    tap_key(key_mod_tap);
    key_mod_tap.press();
    idle_for(TAPPING_TERM + 1);
    VERIFY_AND_CLEAR(driver);

    EXPECT_EMPTY_REPORT(driver);
    EXPECT_REPORT(driver, (KC_DEL));
    key_shift.press();
    idle_for(501);
    VERIFY_AND_CLEAR(driver);

    EXPECT_REPORT(driver, (KC_LSFT));
    EXPECT_EMPTY_REPORT(driver);
    EXPECT_REPORT(driver, (KC_BSPC));
    key_shift.release();
    idle_for(501);
    VERIFY_AND_CLEAR(driver);

    EXPECT_EMPTY_REPORT(driver);
    key_mod_tap.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);
}

// The events after a tap may be processed right away, so the replacement is held for TAP_CODE_DELAY.
TEST_F(KeyOverrideTapHold, replacement_is_held_for_tap_code_delay) {
    TestDriver driver;
    InSequence s;
    KeymapKey  key_shift(0, 0, 0, KC_LSFT);
    KeymapKey  key_mod_tap(0, 1, 0, RCTL_T(KC_BSPC));
    set_keymap({key_shift, key_mod_tap});

    uint32_t pressed_time = 0;
    EXPECT_REPORT(driver, (KC_LSFT));
    EXPECT_EMPTY_REPORT(driver);
    EXPECT_REPORT(driver, (KC_DEL)).WillOnce([&](report_keyboard_t &) { pressed_time = timer_read32(); });
    EXPECT_REPORT(driver, (KC_LSFT)).WillOnce([&](report_keyboard_t &) { EXPECT_GE(timer_elapsed32(pressed_time), TAP_CODE_DELAY); });
    EXPECT_EMPTY_REPORT(driver);
    key_shift.press();
    run_one_scan_loop();
    tap_key(key_mod_tap);
    key_shift.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);
}

// Same if another key is pressed before the mod-tap key is released.
TEST_F(KeyOverrideTapHold, replacement_is_held_for_tap_code_delay_in_rolled_press) {
    TestDriver driver;
    InSequence s;
    KeymapKey  key_shift(0, 0, 0, KC_LSFT);
    KeymapKey  key_mod_tap(0, 1, 0, RCTL_T(KC_BSPC));
    KeymapKey  key_regular(0, 2, 0, KC_C);
    set_keymap({key_shift, key_mod_tap, key_regular});

    uint32_t pressed_time = 0;
    EXPECT_REPORT(driver, (KC_LSFT));
    EXPECT_EMPTY_REPORT(driver);
    EXPECT_REPORT(driver, (KC_DEL)).WillOnce([&](report_keyboard_t &) { pressed_time = timer_read32(); });
    EXPECT_REPORT(driver, (KC_LSFT)).WillOnce([&](report_keyboard_t &) { EXPECT_GE(timer_elapsed32(pressed_time), TAP_CODE_DELAY); });
    EXPECT_REPORT(driver, (KC_LSFT, KC_C));
    EXPECT_REPORT(driver, (KC_LSFT));
    EXPECT_EMPTY_REPORT(driver);
    key_shift.press();
    run_one_scan_loop();
    key_mod_tap.press();
    run_one_scan_loop();
    key_regular.press();
    run_one_scan_loop();
    key_mod_tap.release();
    run_one_scan_loop();
    key_regular.release();
    run_one_scan_loop();
    key_shift.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);
}

// An override whose trigger is the mod-tap keycode itself takes precedence over one for its tap keycode.
TEST_F(KeyOverrideTapHold, mod_tap_keycode_as_trigger_takes_precedence) {
    TestDriver driver;
    KeymapKey  key_shift(0, 0, 0, KC_LSFT);
    KeymapKey  key_mod_tap(0, 1, 0, RCTL_T(KC_X));
    set_keymap({key_shift, key_mod_tap});

    EXPECT_REPORT(driver, (KC_LSFT));
    key_shift.press();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    EXPECT_EMPTY_REPORT(driver).Times(AnyNumber());
    EXPECT_REPORT(driver, (KC_Y));
    EXPECT_REPORT(driver, (KC_LSFT));
    tap_key(key_mod_tap);
    VERIFY_AND_CLEAR(driver);

    EXPECT_EMPTY_REPORT(driver);
    key_shift.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);
}

// KC_NO as a trigger means "no key", so tapping LT(1, KC_NO) must not count as releasing that trigger.
TEST_F(KeyOverrideTapHold, tapped_layer_tap_key_without_tap_keycode_is_not_the_no_key_trigger) {
    TestDriver driver;
    KeymapKey  key_alt(0, 0, 0, KC_LALT);
    KeymapKey  key_layer_tap(0, 1, 0, LT(1, KC_NO));
    set_keymap({key_alt, key_layer_tap});

    EXPECT_EMPTY_REPORT(driver).Times(AnyNumber());
    EXPECT_REPORT(driver, (KC_F13));
    key_alt.press();
    idle_for(501);
    VERIFY_AND_CLEAR(driver);

    EXPECT_NO_REPORT(driver);
    tap_key(key_layer_tap);
    VERIFY_AND_CLEAR(driver);

    EXPECT_REPORT(driver, (KC_LALT));
    EXPECT_EMPTY_REPORT(driver);
    key_alt.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);
}
