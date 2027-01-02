// Copyright 2026 Andreas Hirschauer
// SPDX-License-Identifier: GPL-2.0-or-later

// Continuous WS2812 traffic correlates with USB resets on this board.
// Compare completed RGB Matrix frames after effects and indicators have
// both rendered. QMK's RP2040 vendor driver still handles PIO and DMA.

#include <string.h>

#include "rgb_matrix.h"
#include "ws2812.h"

static rgb_t pending[RGB_MATRIX_LED_COUNT];
static rgb_t last_sent[RGB_MATRIX_LED_COUNT];
static bool  frame_valid;

static void init(void) {
    ws2812_init();
    // The first frame must reach the LEDs even when it is all black.
    frame_valid = false;
}

static void set_color(int index, uint8_t r, uint8_t g, uint8_t b) {
    pending[index] = (rgb_t){r, g, b};
}

static void set_color_all(uint8_t r, uint8_t g, uint8_t b) {
    for (int i = 0; i < RGB_MATRIX_LED_COUNT; i++) {
        set_color(i, r, g, b);
    }
}

static void flush(void) {
    if (frame_valid && memcmp(pending, last_sent, sizeof(pending)) == 0) {
        return;
    }
    for (int i = 0; i < RGB_MATRIX_LED_COUNT; i++) {
        ws2812_set_color(i, pending[i].r, pending[i].g, pending[i].b);
    }
    ws2812_flush();
    memcpy(last_sent, pending, sizeof(pending));
    frame_valid = true;
}

const rgb_matrix_driver_t rgb_matrix_driver = {
    .init          = init,
    .set_color     = set_color,
    .set_color_all = set_color_all,
    .flush         = flush,
};
