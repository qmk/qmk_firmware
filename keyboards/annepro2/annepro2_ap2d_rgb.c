/* Copyright 2026 pleban21 (@pleban21)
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

/*
 * Anne Pro 2D (AP2D) direct-drive RGB.
 *
 * The LEDs hang off one AW20216S-compatible controller on SPI0, which is a
 * different bus from the external flash (SPI1, owned by spi_master). Wiring,
 * register values, SPI format and the LED map are those of the official KEY
 * firmware 3.08 (init 0x12302, frame update 0x12214, LED map 0x123C4).
 */

#include "annepro2_ap2d.h"

#ifdef RGB_MATRIX_ENABLE

#    include "hal.h"
#    include "rgb_matrix.h"
#    include "wait.h"

#    define AW_PAGE_FUNCTION 0xA0
#    define AW_PAGE_PWM 0xA2
#    define AW_PAGE_SCALING 0xA4

#    define AW_REG_CONFIGURATION 0x00
#    define AW_REG_GLOBAL_CURRENT 0x01
#    define AW_REG_RESET 0x2F

#    define AW_CONFIGURATION_ENABLE 0xB1 // SW1-SW12, chip enabled
#    define AW_RESET_MAGIC 0xAE
#    define AW_CHANNEL_COUNT 216
#    define AW_HEADER_SIZE 2

/* 48 MHz / (2 * (2 + 1)) = 8 MHz, SPI mode 3. */
#    define AP2D_RGB_SPI_PRESCALER 2
#    define AP2D_RGB_SPI_SR_BUSY (1U << 8)
#    define AP2D_RGB_SPI_TIMEOUT 10000

/* First (red) channel of every LED, in the order of rgb_matrix.layout. */
static const uint8_t led_channel[] = {
    0,  18, 36, 54, 72,  90,  108, 126, 144, 162, 180, 198, 15, 33, // row 0
    3,  21, 39, 57, 75,  93,  111, 129, 147, 165, 183, 201, 69, 87, // row 1
    6,  24, 42, 60, 78,  96,  114, 132, 150, 168, 186, 204, 123,    // row 2
    9,  45, 63, 81, 99,  117, 135, 153, 171, 189, 207, 141,         // row 3
    12, 48, 66, 120, 174, 192, 210, 138,                            // row 4
};
_Static_assert(sizeof(led_channel) == RGB_MATRIX_LED_COUNT, "AP2D LED map does not match rgb_matrix.layout");

static uint8_t frame[AW_HEADER_SIZE + AW_CHANNEL_COUNT] = {AW_PAGE_PWM, 0};
static bool    frame_dirty;
static bool    controller_ready;
static bool    powered_down;

static bool spi_wait(uint32_t mask, uint32_t expected) {
    for (uint32_t i = 0; i < AP2D_RGB_SPI_TIMEOUT; i++) {
        if ((SPI0->SR & mask) == expected) {
            return true;
        }
    }
    return false;
}

static bool aw_write(const uint8_t *data, size_t size) {
    bool ok = true;

    gpio_write_pin_low(AP2D_RGB_CS_PIN);
    for (size_t i = 0; ok && i < size; i++) {
        ok = spi_wait(SPI_SR_TXBE, SPI_SR_TXBE);
        if (ok) {
            SPI0->DR = data[i];
        }
    }
    ok = spi_wait(SPI_SR_TXE | AP2D_RGB_SPI_SR_BUSY, SPI_SR_TXE) && ok;
    gpio_write_pin_high(AP2D_RGB_CS_PIN);
    return ok;
}

static bool aw_write_register(uint8_t page, uint8_t reg, uint8_t value) {
    const uint8_t data[] = {page, reg, value};
    return aw_write(data, sizeof(data));
}

static void controller_init(void) {
    gpio_write_pin_high(AP2D_LED_POWER_PIN);
    gpio_write_pin_high(AP2D_RGB_ENABLE_PIN);
    wait_ms(2);

    bool ok = aw_write_register(AW_PAGE_FUNCTION, AW_REG_RESET, AW_RESET_MAGIC);
    wait_ms(3);
    ok = aw_write_register(AW_PAGE_FUNCTION, AW_REG_CONFIGURATION, AW_CONFIGURATION_ENABLE) && ok;
    wait_ms(1);
    ok = aw_write_register(AW_PAGE_FUNCTION, AW_REG_GLOBAL_CURRENT, AP2D_RGB_GLOBAL_CURRENT) && ok;
    for (uint8_t i = 0; ok && i < AW_CHANNEL_COUNT; i++) {
        ok = aw_write_register(AW_PAGE_SCALING, i, 0xFF);
    }

    controller_ready = ok;
    frame_dirty      = true;
}

static void ap2d_rgb_init(void) {
    gpio_write_pin_high(AP2D_RGB_CS_PIN);
    palSetLineMode(AP2D_RGB_CS_PIN, AP2D_GPIO_OUTPUT);
    gpio_write_pin_low(AP2D_RGB_ENABLE_PIN);
    palSetLineMode(AP2D_RGB_ENABLE_PIN, AP2D_GPIO_OUTPUT);
    palSetLineMode(AP2D_LED_POWER_PIN, AP2D_GPIO_OUTPUT);

    CKCU->APBCCR0 |= CKCU_APBCCR0_SPI0EN;
    SPI0->CR0 = SPI_CR0_SELOEN;
    SPI0->CR1 = SPI_CR1_MODE | SPI_CR1_FORMAT_MODE3 | 8;
    SPI0->CPR = AP2D_RGB_SPI_PRESCALER;
    SPI0->FCR = 0;
    SPI0->IER = 0;
    SPI0->CR0 |= SPI_CR0_SPIEN;

    palSetLineMode(AP2D_RGB_SCK_PIN, PAL_MODE_HT32_AF(AFIO_SPI));
    palSetLineMode(AP2D_RGB_MOSI_PIN, PAL_MODE_HT32_AF(AFIO_SPI));
    palSetLineMode(AP2D_RGB_MISO_PIN, PAL_MODE_HT32_AF(AFIO_SPI));

    controller_init();
}

static void ap2d_rgb_set_color(int index, uint8_t r, uint8_t g, uint8_t b) {
    if (index < 0 || index >= RGB_MATRIX_LED_COUNT) {
        return;
    }

    uint8_t *led = &frame[AW_HEADER_SIZE + led_channel[index]];
    if (led[0] != r || led[1] != g || led[2] != b) {
        led[0]      = r;
        led[1]      = g;
        led[2]      = b;
        frame_dirty = true;
    }
}

static void ap2d_rgb_set_color_all(uint8_t r, uint8_t g, uint8_t b) {
    for (int i = 0; i < RGB_MATRIX_LED_COUNT; i++) {
        ap2d_rgb_set_color(i, r, g, b);
    }
}

static void ap2d_rgb_flush(void) {
    if (powered_down) {
        return;
    }
    if (!controller_ready) {
        controller_init();
    }
    if (controller_ready && frame_dirty) {
        controller_ready = aw_write(frame, sizeof(frame));
        frame_dirty      = !controller_ready;
    }
}

void ap2d_rgb_power_down(void) {
    gpio_write_pin_low(AP2D_RGB_ENABLE_PIN);
    gpio_write_pin_low(AP2D_LED_POWER_PIN);
    powered_down = true;
}

void ap2d_rgb_power_up(void) {
    /* The registers are lost with the supply; flush() programs them again. */
    if (powered_down) {
        powered_down     = false;
        controller_ready = false;
    }
}

const rgb_matrix_driver_t rgb_matrix_driver = {
    .init          = ap2d_rgb_init,
    .flush         = ap2d_rgb_flush,
    .set_color     = ap2d_rgb_set_color,
    .set_color_all = ap2d_rgb_set_color_all,
};

#endif
