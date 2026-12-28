// Copyright 2026 QMK
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include <stdbool.h>
#include <stdint.h>

/**
 * \brief Send the next changed chunk of an LED driver's buffers.
 *
 * Each chunk is visited once per pass, so that a chunk which is constantly
 * being changed cannot hold back the others.
 *
 * \param driver_count The number of driver ICs.
 * \param chunk_count The number of chunks in the buffer of each IC.
 * \param flush_chunk Sends the given chunk if it has changed, selecting its page first if asked to. Returns whether it was sent.
 *                    Should always be inlined, as it is called for every chunk, changed or not.
 *
 * \return false once the pass is complete.
 */
static inline __attribute__((always_inline)) bool partial_flush(uint8_t driver_count, uint8_t chunk_count, bool (*flush_chunk)(uint8_t index, uint8_t chunk, bool select_page)) {
    static uint8_t index = 0;
    static uint8_t chunk = 0;

    for (; index < driver_count; index++, chunk = 0) {
        while (chunk < chunk_count) {
            // The page may have been changed since the previous chunk.
            if (flush_chunk(index, chunk++, true)) {
                return true;
            }
        }
    }

    index = 0;
    return false;
}
