// Copyright 2026 Google LLC
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     https://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#include "keyboard_report_util.hpp"
#include "keycode.h"
#include "test_common.hpp"
#include "action_tapping.h"
#include "test_fixture.hpp"
#include "test_keymap_key.hpp"

using testing::_;
using testing::InSequence;

// Some edge-case scenarios occur under mixed per-key tap-hold options. Here:
//
// | Key          | Tapping term | Permissive Hold? | HOOKP? | Quick Tap term? |
// |--------------|--------------|------------------|--------|-----------------|
// | LCTL_T(KC_A) |          300 |               no |     no |             200 |
// | LSFT_T(KC_S) |          100 |               no |     no |               0 |
// | LALT_T(KC_D) |          200 |              yes |     no |             200 |
// | LGUI_T(KC_F) |          200 |               no |    yes |             200 |
extern "C" {
uint16_t get_tapping_term(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case LCTL_T(KC_A):
            return 300;
        case LSFT_T(KC_S):
            return 100;
        default:
            return TAPPING_TERM;
    }
}

bool get_permissive_hold(uint16_t keycode, keyrecord_t *record) {
    return keycode == LALT_T(KC_D);
}

bool get_hold_on_other_key_press(uint16_t keycode, keyrecord_t *record) {
    return keycode == LGUI_T(KC_F);
}

uint16_t get_quick_tap_term(uint16_t keycode, keyrecord_t *record) {
    return keycode == LSFT_T(KC_S) ? 0 : QUICK_TAP_TERM;
}
}

class PerKeyOptions : public TestFixture {};

TEST_F(PerKeyOptions, clear_weak_shifts) {
    TestDriver driver;
    auto       mt_a        = KeymapKey(0, 0, 1, LCTL_T(KC_A));
    auto       mt_d        = KeymapKey(0, 2, 1, LALT_T(KC_D));
    auto       mt_f        = KeymapKey(0, 3, 1, LGUI_T(KC_F));
    auto       shifted_key = KeymapKey(0, 5, 1, S(KC_1));
    auto       key_j       = KeymapKey(0, 6, 1, KC_J);
    auto       mt_k        = KeymapKey(0, 7, 1, RALT_T(KC_K));

    set_keymap({mt_a, mt_d, mt_f, shifted_key, key_j, mt_k});

    EXPECT_NO_REPORT(driver);
    mt_a.press();
    idle_for(10);
    shifted_key.press();
    idle_for(10);
    mt_d.press();
    idle_for(10);
    key_j.press();
    idle_for(10);
    VERIFY_AND_CLEAR(driver);

    {
        InSequence s;
        EXPECT_REPORT(driver, (KC_A));
        EXPECT_REPORT(driver, (KC_LSFT, KC_A));
        EXPECT_REPORT(driver, (KC_LSFT, KC_A, KC_1));
    }
    mt_a.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    // Permissive Hold settling promoted LALT_T(KC_D) as held clears
    // pre-existing weak shift from S(KC_1).
    {
        InSequence s;
        EXPECT_REPORT(driver, (KC_LALT, KC_A, KC_1));
        EXPECT_REPORT(driver, (KC_LALT, KC_A, KC_1, KC_J));
        EXPECT_REPORT(driver, (KC_LALT, KC_1, KC_J));
        EXPECT_REPORT(driver, (KC_LALT, KC_1));
    }
    key_j.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    EXPECT_REPORT(driver, (KC_LALT));
    shifted_key.release();
    run_one_scan_loop();
    EXPECT_EMPTY_REPORT(driver);
    mt_d.release();
    idle_for(301);
    EXPECT_EQ(get_mods(), 0);
    EXPECT_EQ(get_weak_mods(), 0);
    VERIFY_AND_CLEAR(driver);

    EXPECT_NO_REPORT(driver);
    mt_a.press();
    idle_for(10);
    shifted_key.press();
    idle_for(10);
    mt_f.press();
    idle_for(10);
    key_j.press();
    idle_for(10);
    VERIFY_AND_CLEAR(driver);

    // Hold On Other Key Press settling promoted LGUI_T(KC_F) as held clears
    // pre-existing weak Shift from S(KC_1).
    {
        InSequence s;
        EXPECT_REPORT(driver, (KC_A));
        EXPECT_REPORT(driver, (KC_LSFT, KC_A));
        EXPECT_REPORT(driver, (KC_LSFT, KC_A, KC_1));
        EXPECT_REPORT(driver, (KC_LGUI, KC_A, KC_1));
        EXPECT_REPORT(driver, (KC_LGUI, KC_A, KC_1, KC_J));
        EXPECT_REPORT(driver, (KC_LGUI, KC_1, KC_J));
    }
    mt_a.release();
    idle_for(2);
    VERIFY_AND_CLEAR(driver);

    EXPECT_REPORT(driver, (KC_LGUI, KC_1));
    key_j.release();
    run_one_scan_loop();
    EXPECT_REPORT(driver, (KC_LGUI));
    shifted_key.release();
    run_one_scan_loop();
    EXPECT_EMPTY_REPORT(driver);
    mt_f.release();
    idle_for(301);
    EXPECT_EQ(get_mods(), 0);
    EXPECT_EQ(get_weak_mods(), 0);
    VERIFY_AND_CLEAR(driver);

    EXPECT_NO_REPORT(driver);
    mt_a.press();
    idle_for(10);
    mt_k.press();
    idle_for(10);
    mt_k.release();
    idle_for(10);
    mt_k.press();
    idle_for(210);
    shifted_key.press();
    idle_for(10);
    key_j.press();
    idle_for(10);
    VERIFY_AND_CLEAR(driver);

    // Regular key press delivered in the after-TAPPING_TERM tap.count > 0
    // branch clears weak Shift set by an earlier key in that branch.
    {
        InSequence s;
        EXPECT_REPORT(driver, (KC_A));
        EXPECT_REPORT(driver, (KC_A, KC_K));
        EXPECT_REPORT(driver, (KC_A));
        EXPECT_REPORT(driver, (KC_A, KC_K));
        EXPECT_REPORT(driver, (KC_LSFT, KC_A, KC_K));
        EXPECT_REPORT(driver, (KC_LSFT, KC_A, KC_K, KC_1));
        EXPECT_REPORT(driver, (KC_A, KC_K, KC_1, KC_J));
        EXPECT_REPORT(driver, (KC_K, KC_1, KC_J));
    }
    mt_a.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    EXPECT_REPORT(driver, (KC_K, KC_1));
    key_j.release();
    run_one_scan_loop();
    EXPECT_REPORT(driver, (KC_K));
    shifted_key.release();
    run_one_scan_loop();
    EXPECT_EMPTY_REPORT(driver);
    mt_k.release();
    idle_for(301);
    EXPECT_EQ(get_mods(), 0);
    EXPECT_EQ(get_weak_mods(), 0);
    VERIFY_AND_CLEAR(driver);
}
