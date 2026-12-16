// Copyright 2026 Nick Brassel (@tzarc)
// SPDX-License-Identifier: GPL-2.0-or-later

#include "action_util.h"
#include "keyboard_report_util.hpp"
#include "test_common.hpp"
#include "timer.h"

using testing::_;
using testing::AnyNumber;
using testing::InSequence;
using testing::InvokeWithoutArgs;

// NKRO_BOOT_COMPAT_ENABLE routes send_keyboard_report() through the combined report, where
// EXPECT_REPORT checks the boot view and the bitfield together. See
// tests/progressive_keyboard_reports for why the core calls are `::`-qualified.

class ProgressiveKeyboardReportsNkroBootCompat : public TestFixture {};

TEST_F(ProgressiveKeyboardReportsNkroBootCompat, ModifierIsReportedBeforeKeyOnPress) {
    TestDriver driver;
    InSequence s;

    EXPECT_REPORT(driver, (KC_LEFT_SHIFT));
    EXPECT_REPORT(driver, (KC_LEFT_SHIFT, KC_A));

    ::add_mods(MOD_BIT(KC_LEFT_SHIFT));
    ::add_key(KC_A);
    send_keyboard_report();

    VERIFY_AND_CLEAR(driver);
}

TEST_F(ProgressiveKeyboardReportsNkroBootCompat, KeyIsReleasedBeforeModifierOnRelease) {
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

TEST_F(ProgressiveKeyboardReportsNkroBootCompat, PlainKeyPressSendsSingleReport) {
    TestDriver driver;

    EXPECT_REPORT(driver, (KC_A)).Times(1);

    ::add_key(KC_A);
    send_keyboard_report();

    VERIFY_AND_CLEAR(driver);
}

// B takes over A's slot in the same report as the mods change. Neither view may show A with the
// new mods.
TEST_F(ProgressiveKeyboardReportsNkroBootCompat, ReusedSlotKeyIsReleasedBeforeModsApply) {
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

// A seventh key has no slot in the boot view, so its release shows up in the bitfield alone.
TEST_F(ProgressiveKeyboardReportsNkroBootCompat, BitfieldOnlyKeyIsReleasedBeforeModsApply) {
    TestDriver driver;

    /* Establish the held state: A to G. */
    EXPECT_ANY_REPORT(driver).Times(AnyNumber());
    for (uint8_t key = KC_A; key <= KC_G; ++key) {
        ::add_key(key);
    }
    send_keyboard_report();
    VERIFY_AND_CLEAR(driver);

    InSequence s;

    EXPECT_REPORT(driver, (KC_A, KC_B, KC_C, KC_D, KC_E, KC_F));
    EXPECT_REPORT(driver, (KC_LEFT_SHIFT, KC_A, KC_B, KC_C, KC_D, KC_E, KC_F));

    ::del_key(KC_G);
    ::add_mods(MOD_BIT(KC_LEFT_SHIFT));
    send_keyboard_report();

    VERIFY_AND_CLEAR(driver);
}

TEST_F(ProgressiveKeyboardReportsNkroBootCompat, DelayIsInsertedBetweenSubReports) {
    TestDriver driver;
    InSequence s;

    uint32_t first_time  = 0;
    uint32_t second_time = 0;
    EXPECT_REPORT(driver, (KC_LEFT_SHIFT)).WillOnce(InvokeWithoutArgs([&]() { first_time = timer_read32(); }));
    EXPECT_REPORT(driver, (KC_LEFT_SHIFT, KC_A)).WillOnce(InvokeWithoutArgs([&]() { second_time = timer_read32(); }));

    ::add_mods(MOD_BIT(KC_LEFT_SHIFT));
    ::add_key(KC_A);
    send_keyboard_report();

    EXPECT_EQ(second_time - first_time, PROGRESSIVE_REPORT_DELAY);
    VERIFY_AND_CLEAR(driver);
}
