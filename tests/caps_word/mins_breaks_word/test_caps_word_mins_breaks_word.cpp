// Copyright 2026 Hasit Bhatt
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 2 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with this program.  If not, see <http://www.gnu.org/licenses/>.

#include "keyboard_report_util.hpp"
#include "keycode.h"
#include "test_common.hpp"
#include "test_fixture.hpp"
#include "test_keymap_key.hpp"

using ::testing::AnyNumber;
using ::testing::AnyOf;
using ::testing::InSequence;

class CapsWordMinsBreaksWord : public TestFixture {};

// Tests that with CAPS_WORD_MINS_BREAKS_WORD, KC_MINS is not shifted.
TEST_F(CapsWordMinsBreaksWord, MinsIsNotShifted) {
    clear_weak_mods();
    EXPECT_FALSE(caps_word_press_user(KC_MINS));
    EXPECT_EQ(get_weak_mods(), 0);
}

// Tests that typing "A, -, B" produces "Shift+A, -, B".
TEST_F(CapsWordMinsBreaksWord, DashTurnsOffCapsWord) {
    TestDriver driver;
    KeymapKey  key_a(0, 0, 0, KC_A);
    KeymapKey  key_mins(0, 1, 0, KC_MINS);
    KeymapKey  key_b(0, 2, 0, KC_B);
    set_keymap({key_a, key_mins, key_b});

    // Allow any number of reports with no keys or only KC_LSFT.
    // clang-format off
    EXPECT_CALL(driver, send_keyboard_mock(AnyOf(
                KeyboardReport(),
                KeyboardReport(KC_LSFT))))
        .Times(AnyNumber());
    // clang-format on

    { // Expect: "Shift+A, -, B".
        InSequence s;
        EXPECT_REPORT(driver, (KC_LSFT, KC_A));
        EXPECT_REPORT(driver, (KC_MINS));
        EXPECT_REPORT(driver, (KC_B));
    }

    // Turn on Caps Word and tap "A, -, B".
    caps_word_on();
    tap_keys(key_a, key_mins, key_b);

    EXPECT_FALSE(is_caps_word_on());
    VERIFY_AND_CLEAR(driver);
}
