/* Copyright 2026 QMK
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#include "action_util.h"
#include "keyboard_report_util.hpp"
#include "test_common.hpp"

using testing::_;
using testing::AnyNumber;
using testing::InSequence;

// These tests call the core report builders directly, so that a modifier change and a key change
// land in the same send_keyboard_report(). The calls are qualified with `::` because
// TestFixture::add_key(KeymapKey) shadows the core ::add_key(uint8_t) inside a test body.

class ProgressiveKeyboardReports : public TestFixture {};

TEST_F(ProgressiveKeyboardReports, ModifierIsReportedBeforeKeyOnPress) {
    TestDriver driver;
    InSequence s;

    EXPECT_REPORT(driver, (KC_LEFT_SHIFT));
    EXPECT_REPORT(driver, (KC_LEFT_SHIFT, KC_A));

    ::add_mods(MOD_BIT(KC_LEFT_SHIFT));
    ::add_key(KC_A);
    send_keyboard_report();

    VERIFY_AND_CLEAR(driver);
}

TEST_F(ProgressiveKeyboardReports, KeyIsReleasedBeforeModifierOnRelease) {
    TestDriver driver;

    /* Establish the held state: Shift + A. */
    EXPECT_ANY_REPORT(driver).Times(AnyNumber());
    ::add_mods(MOD_BIT(KC_LEFT_SHIFT));
    ::add_key(KC_A);
    send_keyboard_report();
    VERIFY_AND_CLEAR(driver);

    InSequence s;

    EXPECT_REPORT(driver, (KC_LEFT_SHIFT));
    EXPECT_EMPTY_REPORT(driver);

    ::del_mods(MOD_BIT(KC_LEFT_SHIFT));
    ::del_key(KC_A);
    send_keyboard_report();

    VERIFY_AND_CLEAR(driver);
}

TEST_F(ProgressiveKeyboardReports, PlainKeyPressSendsSingleReport) {
    TestDriver driver;

    EXPECT_REPORT(driver, (KC_A)).Times(1);

    ::add_key(KC_A);
    send_keyboard_report();

    VERIFY_AND_CLEAR(driver);
}

TEST_F(ProgressiveKeyboardReports, KeySwapSendsSingleReport) {
    TestDriver driver;

    /* Establish the held state: A. */
    EXPECT_ANY_REPORT(driver).Times(AnyNumber());
    ::add_key(KC_A);
    send_keyboard_report();
    VERIFY_AND_CLEAR(driver);

    EXPECT_REPORT(driver, (KC_B)).Times(1);

    ::del_key(KC_A);
    ::add_key(KC_B);
    send_keyboard_report();

    VERIFY_AND_CLEAR(driver);
}

TEST_F(ProgressiveKeyboardReports, ModsOnlyChangeSendsSingleReport) {
    TestDriver driver;

    EXPECT_REPORT(driver, (KC_LEFT_SHIFT)).Times(1);

    ::add_mods(MOD_BIT(KC_LEFT_SHIFT));
    send_keyboard_report();

    VERIFY_AND_CLEAR(driver);
}

// B takes over A's slot in the same report as the mods change. The host must never see A with
// the new mods.
TEST_F(ProgressiveKeyboardReports, ReusedSlotKeyIsReleasedBeforeModsApply) {
    TestDriver driver;

    /* Establish the held state: A. */
    EXPECT_ANY_REPORT(driver).Times(AnyNumber());
    ::add_key(KC_A);
    send_keyboard_report();
    VERIFY_AND_CLEAR(driver);

    InSequence s;

    EXPECT_EMPTY_REPORT(driver);
    EXPECT_REPORT(driver, (KC_LEFT_SHIFT));
    EXPECT_REPORT(driver, (KC_LEFT_SHIFT, KC_B));

    ::del_key(KC_A);
    ::add_key(KC_B);
    ::add_mods(MOD_BIT(KC_LEFT_SHIFT));
    send_keyboard_report();

    VERIFY_AND_CLEAR(driver);
}
