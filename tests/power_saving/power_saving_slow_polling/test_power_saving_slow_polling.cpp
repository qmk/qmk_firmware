// Copyright 2026 QMK
// SPDX-License-Identifier: GPL-2.0-or-later

#include "test_common.hpp"

extern "C" {
#include "platform_idle_mock.h"
#include "power_saving.h"
}

class PowerSavingSlowPolling : public TestFixture {};

TEST_F(PowerSavingSlowPolling, ScansMoreOftenThanTheComputerPolls) {
    EXPECT_EQ(POWER_SAVING_SCAN_INTERVAL_US, 2000);

    power_saving_task(); // sets the start of the pass
    power_saving_task();
    EXPECT_EQ(mock_idle_last_wait(), 2 * MOCK_IDLE_TICKS_PER_MS);
}
