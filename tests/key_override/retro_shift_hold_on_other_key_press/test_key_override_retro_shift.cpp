// Copyright 2026 Mansur Akhmadi (@mansur-akhmadi)
// SPDX-License-Identifier: GPL-2.0-or-later

#include "keyboard_report_util.hpp"
#include "keycode.h"
#include "test_common.hpp"
#include "test_fixture.hpp"
#include "test_keymap_key.hpp"

using ::testing::_;
using ::testing::AnyNumber;
using ::testing::AtLeast;

extern "C" bool get_auto_shifted_key(uint16_t keycode, keyrecord_t *record) {
    return !IS_MODIFIER_KEYCODE(keycode);
}

class KeyOverrideRetroShift : public TestFixture {};

// The mod-tap key is released within the tapping term, but the other key press makes it a hold.
TEST_F(KeyOverrideRetroShift, interrupted_mod_tap_key_does_not_trigger_override) {
    TestDriver driver;
    KeymapKey  key_shift(0, 0, 0, KC_LSFT);
    KeymapKey  key_mod_tap(0, 1, 0, RCTL_T(KC_A));
    KeymapKey  key_regular(0, 2, 0, KC_C);
    set_keymap({key_shift, key_mod_tap, key_regular});

    EXPECT_ANY_REPORT(driver).Times(AnyNumber());
    EXPECT_REPORT(driver, (KC_LSFT, KC_B)).Times(0);
    EXPECT_REPORT(driver, (KC_B)).Times(0);
    EXPECT_REPORT(driver, (KC_LSFT, KC_RCTL)).Times(AtLeast(1));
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
