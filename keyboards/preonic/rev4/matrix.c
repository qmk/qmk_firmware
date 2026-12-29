/* Copyright 2020-2027 Sebastiaan Swinkels (C44Supra) & Jack Humbert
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

#include "matrix.h"
#include <hal_pal.h>
#include <math.h>
#include <wait.h>

#ifndef DEBOUNCE
    #define DEBOUNCE 5
#endif

typedef uint16_t matrix_col_t;

static uint16_t matrix_row_pins[MATRIX_ROWS] = MATRIX_ROW_PINS;
static uint16_t matrix_col_pins[MATRIX_COLS] = MATRIX_COL_PINS;
static uint16_t matrix_transposed[MATRIX_COLS];

void matrix_init_custom(void){
    for (int i = 0; i < MATRIX_COLS; i++){
        gpio_set_pin_output(matrix_col_pins[i]);
        gpio_write_pin_low(matrix_col_pins[i]);
    }

    for (int i = 0; i < MATRIX_ROWS; i++){
        gpio_set_pin_input_low(matrix_row_pins[i]);
    }

    gpio_set_pin_input_low(GP20);
    gpio_set_pin_input_low(GP19);
}

bool matrix_scan_custom(matrix_row_t current_matrix[]){

    bool matrixStateChanged = false;

    for (uint8_t col = 0; col < MATRIX_COLS; col++){
        uint16_t colData = 0;

        gpio_write_pin_high(matrix_col_pins[col]);
        wait_us(20);
        
        for (uint8_t row = 0; row < MATRIX_ROWS; row++){
            colData |= gpio_read_pin(matrix_row_pins[row]) << row;
        }

        gpio_write_pin_low(matrix_col_pins[col]);

        if (matrix_transposed[col] != colData) matrix_transposed[col] = colData;
    }

    for (uint8_t row = 0; row < MATRIX_ROWS; row++){
        uint16_t oldData = current_matrix[row];
        current_matrix[row] = 0;

        for (uint8_t col = 0; col < MATRIX_COLS; col++){
            current_matrix[row] |= ((matrix_transposed[col] & (1 << row) ? 1 : 0) << col);
        }

        matrixStateChanged |= oldData != current_matrix[row];
    }
    return matrixStateChanged;
}

#if defined(ENCODER_ENABLE) || defined(ENCODER_MAP_ENABLE)
#if !defined(PLANCK_ENCODER_SETTLE_PIN_STATE_DELAY)
    #define PLANCK_ENCODER_SETTLE_PIN_STATE_DELAY 20
#endif

void encoder_quadrature_init_pin(uint8_t index, bool pad_b) {
}

uint8_t encoder_quadrature_read_pin(uint8_t index, bool pad_b) {
    pin_t col_pin = pad_b ? GP19 : GP20;
    gpio_set_pin_output(col_pin);
    gpio_write_pin_high(col_pin);
    wait_us(PLANCK_ENCODER_SETTLE_PIN_STATE_DELAY);
    uint8_t ret = gpio_read_pin(matrix_row_pins[index]) ? 0 : 1;
    gpio_set_pin_input_low(col_pin);
    return ret;
}
#endif
