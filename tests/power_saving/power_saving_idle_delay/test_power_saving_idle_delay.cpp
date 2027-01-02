// Copyright 2026 QMK
// SPDX-License-Identifier: GPL-2.0-or-later

#include "test_common.hpp"

extern "C" {
#include "platform_idle_mock.h"
#include "power_saving.h"
}

class PowerSavingIdleDelay : public TestFixture {
   protected:
    // Whether the main loop sleeps at the end of a pass without work
    bool sleeps(void) {
        power_saving_task(); // sets the start of the pass
        uint32_t waits = mock_idle_wait_count();
        power_saving_task();
        return mock_idle_wait_count() != waits;
    }
};

TEST_F(PowerSavingIdleDelay, ScansOncePerMillisecondByDefault) {
    TestDriver driver;
    idle_for(1100);

    EXPECT_EQ(POWER_SAVING_SCAN_INTERVAL_US, 1000);
    EXPECT_TRUE(sleeps());
    EXPECT_EQ(mock_idle_last_wait(), MOCK_IDLE_TICKS_PER_MS);
}

TEST_F(PowerSavingIdleDelay, StartsAfterTheDelay) {
    TestDriver driver;
    KeymapKey  key(0, 0, 0, KC_A);
    set_keymap({key});

    EXPECT_REPORT(driver, (KC_A));
    key.press();
    run_one_scan_loop();
    EXPECT_FALSE(sleeps());

    EXPECT_EMPTY_REPORT(driver);
    key.release();
    run_one_scan_loop();
    EXPECT_FALSE(sleeps());

    idle_for(900);
    EXPECT_FALSE(sleeps());
    idle_for(200);
    EXPECT_TRUE(sleeps());
}

TEST_F(PowerSavingIdleDelay, DoesNotStartWhileAKeyIsHeld) {
    TestDriver driver;
    KeymapKey  key(0, 0, 0, KC_A);
    set_keymap({key});

    EXPECT_REPORT(driver, (KC_A));
    key.press();
    run_one_scan_loop();
    idle_for(5000);
    EXPECT_FALSE(sleeps());

    EXPECT_EMPTY_REPORT(driver);
    key.release();
    run_one_scan_loop();
    EXPECT_FALSE(sleeps());
    idle_for(1100);
    EXPECT_TRUE(sleeps());
}
