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
#include "test_fixture.hpp"
#include "test_keymap_key.hpp"

using testing::AnyNumber;
using testing::AnyOf;
using testing::InSequence;

bool get_custom_auto_shifted_key(uint16_t keycode, keyrecord_t *record) {
    return IS_RETRO(keycode);
}

class RetroShiftWeakMods : public TestFixture {
   protected:
    // Fills unmapped keymap positions with KC_NO or KC_TRNS. With Retro Shift,
    // action_exec() looks up the keycode of an event with the layer that the
    // key position had at its last press, which could be an earlier test.
    void map_unused_positions() {
        for (uint8_t layer = 0; layer < 2; ++layer) {
            for (uint8_t col = 1; col <= 5; ++col) {
                if (!find_key(layer, keypos_t{col, 0})) {
                    add_key(KeymapKey(layer, col, 0, layer == 0 ? KC_NO : KC_TRNS));
                }
            }
        }
    }
};

// In this test, KC_AT sets a weak shift. That weak shift should not leak to the
// following key: "a@cd".
TEST_F(RetroShiftWeakMods, key_behind_tapped_mod_tap_ended_by_next_key_is_not_shifted) {
    TestDriver driver;
    KeymapKey  mt_a(0, 1, 0, LCTL_T(KC_A));
    KeymapKey  key_at(0, 2, 0, KC_AT);
    KeymapKey  key_c(0, 3, 0, KC_C);
    KeymapKey  key_d(0, 4, 0, KC_D);
    set_keymap({mt_a, key_at, key_c, key_d});
    map_unused_positions();

    // Allow any number of empty or modifier-only reports, and of the report
    // in which KC_2 is down without its Shift.
    EXPECT_CALL(driver, send_keyboard_mock(AnyOf(KeyboardReport(), KeyboardReport(KC_LSFT), KeyboardReport(KC_2)))).Times(AnyNumber());
    {
        InSequence s;
        EXPECT_REPORT(driver, (KC_A));
        EXPECT_REPORT(driver, (KC_LSFT, KC_2));
        EXPECT_REPORT(driver, (KC_2, KC_C));
        EXPECT_REPORT(driver, (KC_2, KC_D));
    }

    mt_a.press();
    idle_for(10);
    key_at.press();
    idle_for(10);
    key_c.press();
    idle_for(40);
    key_d.press();
    idle_for(112);
    mt_a.release();
    idle_for(10);
    key_c.release();
    idle_for(10);
    key_d.release();
    idle_for(10);
    key_at.release();
    idle_for(TAPPING_TERM + 10);

    VERIFY_AND_CLEAR(driver);
    EXPECT_EQ(get_mods(), 0); // No stuck mods.
    EXPECT_EQ(get_weak_mods(), 0);
}

// LT(1, KC_B) is tapped: it is down for 30 ms. Its press is delivered while
// KC_AT (LSFT(KC_2)) is held, and the tapping engine holds its release back,
// because LALT_T(KC_D), pressed before that release, is still undecided.
// KC_AT is released more than AUTO_SHIFT_TIMEOUT after the press of
// LT(1, KC_B), before LALT_T(KC_D) is released as a tap. The release of
// another key must not make the tap of LT(1, KC_B) shifted: types "a@bde".
TEST_F(RetroShiftWeakMods, tapped_layer_tap_is_not_shifted_by_later_release_of_another_key) {
    TestDriver driver;
    KeymapKey  mt_a(0, 1, 0, LCTL_T(KC_A));
    KeymapKey  key_at(0, 2, 0, KC_AT);
    KeymapKey  lt_b(0, 3, 0, LT(1, KC_B));
    KeymapKey  mt_d(0, 4, 0, LALT_T(KC_D));
    KeymapKey  key_e(0, 5, 0, KC_E);
    set_keymap({mt_a, key_at, lt_b, mt_d, key_e});
    map_unused_positions();

    // Allow any number of empty reports and of reports with only KC_AT.
    EXPECT_CALL(driver, send_keyboard_mock(AnyOf(KeyboardReport(), KeyboardReport(KC_LSFT), KeyboardReport(KC_2)))).Times(AnyNumber());
    {
        InSequence s;
        EXPECT_REPORT(driver, (KC_A));
        EXPECT_REPORT(driver, (KC_LSFT, KC_2));
        EXPECT_REPORT(driver, (KC_B));
        EXPECT_REPORT(driver, (KC_D));
        EXPECT_REPORT(driver, (KC_E));
    }

    mt_a.press();
    idle_for(10);
    key_at.press();
    idle_for(10);
    lt_b.press();
    idle_for(10);
    mt_d.press();
    idle_for(10);
    mt_a.release();
    idle_for(10);
    lt_b.release();
    idle_for(10);
    key_e.press();
    idle_for(112);
    key_at.release();
    idle_for(6);
    mt_d.release();
    idle_for(10);
    key_e.release();
    idle_for(TAPPING_TERM + 10);

    VERIFY_AND_CLEAR(driver);
    EXPECT_EQ(get_mods(), 0);
    EXPECT_EQ(get_weak_mods(), 0);
}
