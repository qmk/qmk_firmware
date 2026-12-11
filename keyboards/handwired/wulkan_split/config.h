// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

// The LEFT half is the one connected to USB; the right half connects to it via TRRS only.
// Flash this same firmware to BOTH halves: with MASTER_LEFT, the half on USB knows it is the
// left half and the other one knows it is the right half (quantum/split_common/split_util.c).
// Do NOT define MASTER_RIGHT here: it would make the USB-connected half think it is the right
// half, and the two halves would come out swapped.
#define MASTER_LEFT

#define FORCED_SYNC_THROTTLE_MS 100
#define SPLIT_MAX_CONNECTION_ERRORS 10
#define SPLIT_CONNECTION_CHECK_TIMEOUT 500
