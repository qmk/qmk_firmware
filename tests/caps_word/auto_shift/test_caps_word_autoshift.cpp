// Copyright 2022 Google LLC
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

using ::testing::_;
using ::testing::AnyNumber;
using ::testing::AnyOf;
using ::testing::InSequence;

class CapsWord : public TestFixture {
   public:
    void SetUp() override {
        caps_word_off();
    }
};

// Tests that with Auto Shift, letter keys are shifted by Caps Word
// regardless of whether they are released before AUTO_SHIFT_TIMEOUT.
TEST_F(CapsWord, AutoShiftKeys) {
    TestDriver driver;
    KeymapKey  key_a(0, 0, 0, KC_A);
    KeymapKey  key_spc(0, 1, 0, KC_SPC);
    set_keymap({key_a, key_spc});

    // Allow any number of reports with no keys or only KC_LSFT.
    // clang-format off
    EXPECT_CALL(driver, send_keyboard_mock(AnyOf(
                KeyboardReport(),
                KeyboardReport(KC_LSFT))))
        .Times(AnyNumber());
    // clang-format on
    { // Expect: "A, A, space, a".
        InSequence s;
        EXPECT_REPORT(driver, (KC_LSFT, KC_A));
        EXPECT_REPORT(driver, (KC_LSFT, KC_A));
        EXPECT_REPORT(driver, (KC_SPC));
        EXPECT_REPORT(driver, (KC_A));
    }

    // Turn on Caps Word and type "A (quick tap), A (long press), space, A".
    caps_word_on();

    tap_key(key_a);                         // Tap A quickly.
    tap_key(key_a, AUTO_SHIFT_TIMEOUT + 1); // Long press A.
    tap_key(key_spc);
    tap_key(key_a);

    testing::Mock::VerifyAndClearExpectations(&driver);
}

// Rolls "a" into "1": types "A1".
TEST_F(CapsWord, AutoShiftLetterRolledIntoDigit) {
    TestDriver driver;
    KeymapKey  key_a(0, 0, 0, KC_A);
    KeymapKey  key_1(0, 1, 0, KC_1);
    set_keymap({key_a, key_1});

    {
        InSequence s;
        EXPECT_REPORT(driver, (KC_LSFT));
        EXPECT_EMPTY_REPORT(driver);
        EXPECT_REPORT(driver, (KC_LSFT, KC_A));
        EXPECT_REPORT(driver, (KC_LSFT));
        EXPECT_EMPTY_REPORT(driver);
        EXPECT_REPORT(driver, (KC_1));
        EXPECT_EMPTY_REPORT(driver);
    }

    caps_word_on();

    key_a.press();
    idle_for(10);
    key_1.press();
    idle_for(10);
    key_a.release();
    idle_for(10);
    key_1.release();
    idle_for(10);

    testing::Mock::VerifyAndClearExpectations(&driver);
    EXPECT_EQ(get_weak_mods(), 0);
}

// Rolls "1" into "b": types "1B".
TEST_F(CapsWord, AutoShiftDigitRolledIntoLetter) {
    TestDriver driver;
    KeymapKey  key_1(0, 0, 0, KC_1);
    KeymapKey  key_b(0, 1, 0, KC_B);
    set_keymap({key_1, key_b});

    {
        InSequence s;
        EXPECT_REPORT(driver, (KC_LSFT));
        EXPECT_REPORT(driver, (KC_1));
        EXPECT_EMPTY_REPORT(driver);
        EXPECT_REPORT(driver, (KC_LSFT));
        EXPECT_REPORT(driver, (KC_LSFT, KC_B));
        EXPECT_REPORT(driver, (KC_LSFT));
        EXPECT_EMPTY_REPORT(driver);
    }

    caps_word_on();

    key_1.press();
    idle_for(10);
    key_b.press();
    idle_for(10);
    key_1.release();
    idle_for(10);
    key_b.release();
    idle_for(10);

    testing::Mock::VerifyAndClearExpectations(&driver);
    EXPECT_EQ(get_weak_mods(), 0);
}

// Presses a layer key, which Caps Word ignores, while "a" is down: types "A".
TEST_F(CapsWord, AutoShiftLetterThenLayerKey) {
    TestDriver driver;
    KeymapKey  key_a(0, 0, 0, KC_A);
    KeymapKey  key_mo(0, 1, 0, MO(1));
    set_keymap({key_a, key_mo});

    {
        InSequence s;
        EXPECT_REPORT(driver, (KC_LSFT));
        EXPECT_REPORT(driver, (KC_LSFT, KC_A));
        EXPECT_REPORT(driver, (KC_LSFT));
        EXPECT_EMPTY_REPORT(driver);
    }

    caps_word_on();

    key_a.press();
    idle_for(10);
    key_mo.press();
    idle_for(10);
    key_a.release();
    idle_for(10);
    key_mo.release();
    idle_for(10);

    testing::Mock::VerifyAndClearExpectations(&driver);
    EXPECT_EQ(get_weak_mods(), 0);
}

// Similar to above, but with a key queued behind an undecided tap-hold key.
// LCTL_T(KC_D) tapped with "1" pressed while it was undecided: types "D1".
TEST_F(CapsWord, AutoShiftDigitBehindTappedModTap) {
    TestDriver driver;
    KeymapKey  mt_d(0, 0, 0, LCTL_T(KC_D));
    KeymapKey  key_1(0, 1, 0, KC_1);
    set_keymap({mt_d, key_1});

    {
        InSequence s;
        EXPECT_REPORT(driver, (KC_LSFT));
        EXPECT_REPORT(driver, (KC_LSFT, KC_D));
        EXPECT_REPORT(driver, (KC_D));
        EXPECT_EMPTY_REPORT(driver);
        EXPECT_REPORT(driver, (KC_1));
        EXPECT_EMPTY_REPORT(driver);
    }

    caps_word_on();

    mt_d.press();
    idle_for(10);
    key_1.press();
    idle_for(10);
    mt_d.release();
    idle_for(10);
    key_1.release();
    idle_for(10);

    testing::Mock::VerifyAndClearExpectations(&driver);
    EXPECT_EQ(get_weak_mods(), 0);
}

// LT(1, KC_D) tapped with "a" rolled into "1" while undecided: types "DA1".
TEST_F(CapsWord, AutoShiftLetterRolledIntoDigitBehindTappedLayerTap) {
    TestDriver driver;
    KeymapKey  lt_d(0, 0, 0, LT(1, KC_D));
    KeymapKey  key_a(0, 1, 0, KC_A);
    KeymapKey  key_1(0, 2, 0, KC_1);
    set_keymap({lt_d, key_a, key_1});

    {
        InSequence s;
        EXPECT_REPORT(driver, (KC_LSFT));
        EXPECT_REPORT(driver, (KC_LSFT, KC_D));
        EXPECT_REPORT(driver, (KC_D));
        EXPECT_REPORT(driver, (KC_LSFT, KC_D, KC_A));
        EXPECT_REPORT(driver, (KC_LSFT, KC_D));
        EXPECT_REPORT(driver, (KC_D));
        EXPECT_EMPTY_REPORT(driver);
        EXPECT_REPORT(driver, (KC_1));
        EXPECT_EMPTY_REPORT(driver);
    }

    caps_word_on();

    lt_d.press();
    idle_for(10);
    key_a.press();
    idle_for(10);
    key_1.press();
    idle_for(10);
    lt_d.release();
    idle_for(10);
    key_a.release();
    idle_for(10);
    key_1.release();
    idle_for(10);

    testing::Mock::VerifyAndClearExpectations(&driver);
    EXPECT_EQ(get_weak_mods(), 0);
}

// LT(1, KC_D) tapped with "a" and then a layer key pressed while it was
// undecided: types "DA".
TEST_F(CapsWord, AutoShiftLetterThenLayerKeyBehindTappedLayerTap) {
    TestDriver driver;
    KeymapKey  lt_d(0, 0, 0, LT(1, KC_D));
    KeymapKey  key_a(0, 1, 0, KC_A);
    KeymapKey  key_mo(0, 2, 0, MO(1));
    set_keymap({lt_d, key_a, key_mo});

    {
        InSequence s;
        EXPECT_REPORT(driver, (KC_LSFT));
        EXPECT_REPORT(driver, (KC_LSFT, KC_D));
        EXPECT_REPORT(driver, (KC_LSFT, KC_D, KC_A));
        EXPECT_REPORT(driver, (KC_LSFT, KC_D));
        EXPECT_REPORT(driver, (KC_D));
        EXPECT_EMPTY_REPORT(driver);
    }

    caps_word_on();

    lt_d.press();
    idle_for(10);
    key_a.press();
    idle_for(10);
    key_mo.press();
    idle_for(10);
    lt_d.release();
    idle_for(10);
    key_a.release();
    idle_for(10);
    key_mo.release();
    idle_for(10);

    testing::Mock::VerifyAndClearExpectations(&driver);
    EXPECT_EQ(get_weak_mods(), 0);
}
