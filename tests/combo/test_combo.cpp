// Copyright 2023 Stefan Kerkmann (@KarlK90)
// Copyright 2023 @filterpaper
// SPDX-License-Identifier: GPL-2.0-or-later

#include "keyboard_report_util.hpp"
#include "keycode.h"
#include "test_common.h"
#include "test_driver.hpp"
#include "test_fixture.hpp"
#include "test_keymap_key.hpp"

using testing::_;
using testing::InSequence;

class Combo : public TestFixture {};

TEST_F(Combo, combo_modtest_tapped) {
    TestDriver driver;
    KeymapKey  key_y(0, 0, 1, KC_Y);
    KeymapKey  key_u(0, 0, 2, KC_U);
    set_keymap({key_y, key_u});

    EXPECT_REPORT(driver, (KC_SPACE));
    EXPECT_EMPTY_REPORT(driver);
    tap_combo({key_y, key_u});
    VERIFY_AND_CLEAR(driver);
}

TEST_F(Combo, combo_modtest_held_longer_than_tapping_term) {
    TestDriver driver;
    KeymapKey  key_y(0, 0, 1, KC_Y);
    KeymapKey  key_u(0, 0, 2, KC_U);
    set_keymap({key_y, key_u});

    EXPECT_REPORT(driver, (KC_RIGHT_SHIFT));
    EXPECT_EMPTY_REPORT(driver);
    tap_combo({key_y, key_u}, TAPPING_TERM + 1);
    VERIFY_AND_CLEAR(driver);
}

TEST_F(Combo, combo_osmshift_tapped) {
    TestDriver driver;
    KeymapKey  key_z(0, 0, 1, KC_Z);
    KeymapKey  key_x(0, 0, 2, KC_X);
    KeymapKey  key_i(0, 0, 3, KC_I);
    set_keymap({key_z, key_x, key_i});

    EXPECT_NO_REPORT(driver);
    tap_combo({key_z, key_x});
    VERIFY_AND_CLEAR(driver);

    EXPECT_REPORT(driver, (KC_I, KC_LEFT_SHIFT));
    EXPECT_EMPTY_REPORT(driver);
    tap_key(key_i);
    VERIFY_AND_CLEAR(driver);
}

TEST_F(Combo, combo_single_key_twice) {
    TestDriver driver;
    KeymapKey  key_a(0, 0, 1, KC_A);
    set_keymap({key_a});

    EXPECT_REPORT(driver, (KC_B));
    tap_combo({key_a});
    VERIFY_AND_CLEAR(driver);

    EXPECT_REPORT(driver, (KC_B));
    EXPECT_EMPTY_REPORT(driver);
    tap_combo({key_a});
    VERIFY_AND_CLEAR(driver);
}

// Check that KC_NO is ignored in KC_Y + KC_U -> KC_SPACE combo.
TEST_F(Combo, combo_ignores_kc_no) {
    TestDriver driver;
    InSequence s;
    KeymapKey  key_y(0, 0, 1, KC_Y);
    KeymapKey  key_u(0, 0, 2, KC_U);
    KeymapKey  key_no(0, 0, 3, KC_NO);
    set_keymap({key_y, key_u, key_no});

    // Quickly press KC_Y, KC_U, KC_NO.
    EXPECT_NO_REPORT(driver);
    key_y.press();
    run_one_scan_loop();
    key_u.press();
    run_one_scan_loop();
    key_no.press();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    EXPECT_REPORT(driver, (KC_SPACE));
    EXPECT_EMPTY_REPORT(driver);
    key_y.release();
    run_one_scan_loop();
    key_u.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    EXPECT_NO_REPORT(driver);
    key_no.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    // Quickly press KC_NO, KC_Y, KC_U.
    EXPECT_NO_REPORT(driver);
    key_no.press();
    run_one_scan_loop();
    key_y.press();
    run_one_scan_loop();
    key_u.press();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    EXPECT_REPORT(driver, (KC_SPACE));
    EXPECT_EMPTY_REPORT(driver);
    key_y.release();
    run_one_scan_loop();
    key_u.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    EXPECT_NO_REPORT(driver);
    key_no.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);
}

TEST_F(Combo, combo_key_release_before_combo_term) {
    TestDriver driver;
    InSequence s;
    KeymapKey  key_c(0, 0, 1, KC_C);
    KeymapKey  key_d(0, 0, 2, KC_D);
    set_keymap({key_c, key_d});

    EXPECT_NO_REPORT(driver);
    key_c.press();
    run_one_scan_loop();
    key_d.press();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    EXPECT_REPORT(driver, (KC_E));
    EXPECT_EMPTY_REPORT(driver);
    key_c.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    EXPECT_NO_REPORT(driver);
    key_d.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);
}
