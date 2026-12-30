// Copyright 2026 ygtarslan
// SPDX-License-Identifier: GPL-2.0-or-later

#include "gtest/gtest.h"

extern "C" {
#include "action_util.h"
#include "keycode_config.h"
#include "usb_device_state.h"
}

namespace {
report_keyboard_t six_key_report;
report_nkro_t     n_key_report;
} // namespace

extern "C" {
report_keyboard_t *keyboard_report = &six_key_report;
report_nkro_t     *nkro_report     = &n_key_report;
keymap_config_t    keymap_config;
}

class ReportProtocol : public testing::Test {
   protected:
    void SetUp() override {
        *keyboard_report   = {};
        *nkro_report       = {};
        keymap_config.nkro = true;
        usb_device_state_set_protocol(USB_PROTOCOL_BOOT);
    }
};

TEST_F(ReportProtocol, Release6KroKeyAfterSwitchToNkro) {
    add_key_to_report(KC_A);
    add_key_to_report(KC_B);
    ASSERT_TRUE(is_key_pressed(KC_A));

    usb_device_state_set_protocol(USB_PROTOCOL_REPORT);
    ASSERT_FALSE(is_key_pressed(KC_A));
    del_key_from_report(KC_A);

    usb_device_state_set_protocol(USB_PROTOCOL_BOOT);
    EXPECT_FALSE(is_key_pressed(KC_A));
    EXPECT_TRUE(is_key_pressed(KC_B));
}

TEST_F(ReportProtocol, ReleaseNkroKeyAfterSwitchTo6Kro) {
    usb_device_state_set_protocol(USB_PROTOCOL_REPORT);
    add_key_to_report(KC_A);
    add_key_to_report(KC_B);
    ASSERT_TRUE(is_key_pressed(KC_A));

    usb_device_state_set_protocol(USB_PROTOCOL_BOOT);
    ASSERT_FALSE(is_key_pressed(KC_A));
    del_key_from_report(KC_A);

    usb_device_state_set_protocol(USB_PROTOCOL_REPORT);
    EXPECT_FALSE(is_key_pressed(KC_A));
    EXPECT_TRUE(is_key_pressed(KC_B));
}

TEST_F(ReportProtocol, ClearKeysFromBothReports) {
    add_key_to_report(KC_A);
    ASSERT_TRUE(is_key_pressed(KC_A));
    keyboard_report->mods = MOD_BIT(KC_LSFT);

    usb_device_state_set_protocol(USB_PROTOCOL_REPORT);
    add_key_to_report(KC_B);
    ASSERT_TRUE(is_key_pressed(KC_B));
    nkro_report->mods = MOD_BIT(KC_LCTL);

    clear_keys_from_report();
    EXPECT_FALSE(is_key_pressed(KC_B));
    EXPECT_EQ(nkro_report->mods, MOD_BIT(KC_LCTL));

    usb_device_state_set_protocol(USB_PROTOCOL_BOOT);
    EXPECT_FALSE(is_key_pressed(KC_A));
    EXPECT_EQ(keyboard_report->mods, MOD_BIT(KC_LSFT));
}
