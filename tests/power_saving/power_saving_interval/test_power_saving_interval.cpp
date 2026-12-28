// Copyright 2026 QMK
// SPDX-License-Identifier: GPL-2.0-or-later

#include "test_common.hpp"

extern "C" {
#include "platform_idle_mock.h"
#include "power_saving.h"

static bool allowed = true;

bool power_saving_allowed_user(void) {
    return allowed;
}
}

class PowerSavingInterval : public TestFixture {
   public:
    PowerSavingInterval() {
        allowed = true;
        // The first pass sets the start time
        mock_idle_advance_ticks(1000);
        power_saving_task();
    }
};

TEST_F(PowerSavingInterval, WaitsForTheRestOfTheInterval) {
    uint32_t waits = mock_idle_wait_count();
    uint32_t start = platform_idle_ticks();

    // Passes of different length start 2ms = 20 ticks apart all the same
    const uint32_t work[] = {0, 1, 7, 19};
    for (uint32_t i = 0; i < 4; i++) {
        mock_idle_advance_ticks(work[i]);
        power_saving_task();
        EXPECT_EQ(mock_idle_last_wait(), 20 - work[i]);
        EXPECT_EQ(platform_idle_ticks_since(start), 20 * (i + 1));
    }
    EXPECT_EQ(mock_idle_wait_count(), waits + 4);
}

TEST_F(PowerSavingInterval, TheTickCounterCanWrapAround) {
    // The pass ends before the counter wraps around, or after it
    for (uint32_t work : {2, 12}) {
        mock_idle_set_ticks(UINT32_MAX - 4);
        power_saving_task(); // sets the start of the pass

        uint32_t waits = mock_idle_wait_count();
        mock_idle_advance_ticks(work);
        power_saving_task();
        EXPECT_EQ(mock_idle_wait_count(), waits + 1);
        EXPECT_EQ(mock_idle_last_wait(), 20 - work);
    }
}

TEST_F(PowerSavingInterval, DoesNotWaitAfterALongPass) {
    uint32_t waits = mock_idle_wait_count();

    mock_idle_advance_ticks(20);
    power_saving_task();
    mock_idle_advance_ticks(500);
    power_saving_task();
    EXPECT_EQ(mock_idle_wait_count(), waits);

    // The lost time is not made up for by shorter intervals
    power_saving_task();
    EXPECT_EQ(mock_idle_wait_count(), waits + 1);
    EXPECT_EQ(mock_idle_last_wait(), 20);
}

TEST_F(PowerSavingInterval, UserCodeCanForbidIt) {
    uint32_t waits = mock_idle_wait_count();

    allowed = false;
    for (int i = 0; i < 10; i++) {
        mock_idle_advance_ticks(1);
        power_saving_task();
    }
    EXPECT_EQ(mock_idle_wait_count(), waits);

    allowed = true;
    mock_idle_advance_ticks(1);
    power_saving_task();
    EXPECT_EQ(mock_idle_wait_count(), waits + 1);
    EXPECT_EQ(mock_idle_last_wait(), 19);
}

TEST_F(PowerSavingInterval, WaitsWhileAKeyIsHeld) {
    TestDriver driver;
    KeymapKey  key(0, 0, 0, KC_A);
    set_keymap({key});

    EXPECT_REPORT(driver, (KC_A));
    key.press();
    run_one_scan_loop();

    uint32_t waits = mock_idle_wait_count();
    power_saving_task();
    power_saving_task();
    EXPECT_GE(mock_idle_wait_count(), waits + 1);

    EXPECT_EMPTY_REPORT(driver);
    key.release();
    run_one_scan_loop();
}
