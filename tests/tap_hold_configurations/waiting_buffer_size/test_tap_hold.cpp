/* Copyright 2026 QMK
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

#include "keyboard_report_util.hpp"
#include "keycode.h"
#include "test_common.hpp"
#include "action_tapping.h"
#include "test_fixture.hpp"
#include "test_keymap_key.hpp"

using testing::_;
using testing::InSequence;

class WaitingBufferSize : public TestFixture {};

TEST_F(WaitingBufferSize, configured_size_is_used) {
    EXPECT_EQ(WAITING_BUFFER_SIZE, 16);
}

TEST_F(WaitingBufferSize, tap_layer_tap_key_with_four_nested_taps_keeps_all_keys) {
    TestDriver driver;
    InSequence s;
    auto       layer_tap_key = KeymapKey(0, 0, 0, LT(1, KC_A));
    auto       key_c         = KeymapKey(0, 1, 0, KC_C);
    auto       key_d         = KeymapKey(0, 2, 0, KC_D);
    auto       key_g         = KeymapKey(0, 3, 0, KC_G);
    auto       key_h         = KeymapKey(0, 4, 0, KC_H);

    set_keymap({layer_tap_key, key_c, key_d, key_g, key_h});

    /* Press layer-tap key and tap four regular keys within the tapping term: 8 events wait for the decision. */
    EXPECT_NO_REPORT(driver);
    layer_tap_key.press();
    run_one_scan_loop();
    tap_key(key_c);
    tap_key(key_d);
    tap_key(key_g);
    tap_key(key_h);
    VERIFY_AND_CLEAR(driver);

    /* Release layer-tap key within the tapping term: a, c, d, g, h. */
    EXPECT_REPORT(driver, (KC_A));
    EXPECT_REPORT(driver, (KC_A, KC_C));
    EXPECT_REPORT(driver, (KC_A));
    EXPECT_REPORT(driver, (KC_A, KC_D));
    EXPECT_REPORT(driver, (KC_A));
    EXPECT_REPORT(driver, (KC_A, KC_G));
    EXPECT_REPORT(driver, (KC_A));
    EXPECT_REPORT(driver, (KC_A, KC_H));
    EXPECT_REPORT(driver, (KC_A));
    EXPECT_EMPTY_REPORT(driver);
    layer_tap_key.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);
}
