// Copyright 2023 Stefan Kerkmann (@KarlK90)
// Copyright 2023 @filterpaper
// SPDX-License-Identifier: GPL-2.0-or-later

#include "keyboard_report_util.hpp"
#include "keycode.h"
#include "test_common.h"
#include "test_common.hpp"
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

static uint32_t input_activity;
static uint32_t matrix_activity;

extern "C" bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    input_activity  = last_input_activity_time();
    matrix_activity = last_matrix_activity_time();
    return true;
}

TEST_F(Combo, activity_tracks_physical_changes_before_key_processing) {
    TestDriver driver;
    KeymapKey  key_i(0, 0, 1, KC_I);
    KeymapKey  key_y(0, 0, 2, KC_Y);
    set_keymap({key_i, key_y});

    // A regular key is processed in the scan that detected the change.
    idle_for(100);
    EXPECT_REPORT(driver, (KC_I));
    const uint32_t press_time = timer_read32();
    key_i.press();
    run_one_scan_loop();
    EXPECT_EQ(input_activity, press_time);
    EXPECT_EQ(matrix_activity, press_time);

    EXPECT_EMPTY_REPORT(driver);
    const uint32_t release_time = timer_read32();
    key_i.release();
    run_one_scan_loop();
    EXPECT_EQ(input_activity, release_time);
    EXPECT_EQ(matrix_activity, release_time);
    VERIFY_AND_CLEAR(driver);

    // Y is buffered for the Y + U combo. Replaying it must not restart the clock.
    idle_for(100);
    EXPECT_REPORT(driver, (KC_Y));
    const uint32_t buffered_time = timer_read32();
    key_y.press();
    idle_for(COMBO_TERM + 10);
    EXPECT_EQ(input_activity, buffered_time);
    EXPECT_EQ(matrix_activity, buffered_time);
    EXPECT_EQ(last_input_activity_elapsed(), COMBO_TERM + 10);

    EXPECT_EMPTY_REPORT(driver);
    key_y.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);
}
