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

bool get_hold_on_other_key_press(uint16_t keycode, keyrecord_t *record) {
    return keycode == RALT_T(KC_L);
}

class ChordalHoldHoldOnOtherKeyPressPerKey : public TestFixture {};

TEST_F(ChordalHoldHoldOnOtherKeyPressPerKey, queued_hold_clear_weak_shift) {
    TestDriver driver;
    auto       mt_d        = KeymapKey(0, 2, 0, LCTL_T(KC_D));
    auto       mt_l        = KeymapKey(0, 0, 2, RALT_T(KC_L));
    auto       shifted_key = KeymapKey(0, 6, 0, S(KC_1));
    auto       key_j       = KeymapKey(0, 7, 0, KC_J);

    set_keymap({mt_d, mt_l, shifted_key, key_j});

    EXPECT_NO_REPORT(driver);
    mt_d.press();
    idle_for(10);
    mt_l.press();
    idle_for(10);
    shifted_key.press();
    idle_for(10);
    key_j.press();
    idle_for(10);
    VERIFY_AND_CLEAR(driver);

    // LCTL_T(KC_D) has no Hold On Other Key Press, so RALT_T(KC_L), S(KC_1) and
    // KC_J are queued behind it. When LCTL_T(KC_D) is released as a tap, the
    // queued RALT_T(KC_L) settles as held on the queued S(KC_1) press, and
    // waiting_buffer_process_regular() delivers S(KC_1) and KC_J. Particulraly,
    // the weak shift of S(KC_1) must not apply to KC_J.
    {
        InSequence s;
        EXPECT_REPORT(driver, (KC_D));
        EXPECT_REPORT(driver, (KC_RALT, KC_D));
        EXPECT_REPORT(driver, (KC_RALT, KC_LSFT, KC_D));
        EXPECT_REPORT(driver, (KC_RALT, KC_LSFT, KC_D, KC_1));
        EXPECT_REPORT(driver, (KC_RALT, KC_D, KC_1, KC_J));
        EXPECT_REPORT(driver, (KC_RALT, KC_1, KC_J));
    }
    mt_d.release();
    idle_for(10);
    VERIFY_AND_CLEAR(driver);

    EXPECT_REPORT(driver, (KC_RALT, KC_J));
    shifted_key.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    EXPECT_REPORT(driver, (KC_RALT));
    key_j.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    EXPECT_EMPTY_REPORT(driver);
    mt_l.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);
    EXPECT_EQ(get_weak_mods(), 0);
}
