// Copyright 2024 Google LLC
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     https://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#include "keyboard_report_util.hpp"
#include "keycode.h"
#include "test_common.hpp"
#include "action_tapping.h"
#include "test_fixture.hpp"
#include "test_keymap_key.hpp"

using testing::_;
using testing::InSequence;

class ChordalHoldDefault : public TestFixture {};

TEST_F(ChordalHoldDefault, chord_nested_press_settled_as_tap) {
    TestDriver driver;
    InSequence s;
    // Mod-tap key on the left hand.
    auto mod_tap_key = KeymapKey(0, 1, 0, SFT_T(KC_P));
    // Regular key on the right hand.
    auto regular_key = KeymapKey(0, MATRIX_COLS - 1, 0, KC_A);

    set_keymap({mod_tap_key, regular_key});

    // Press mod-tap key.
    EXPECT_NO_REPORT(driver);
    mod_tap_key.press();
    run_one_scan_loop();
    // Tap regular key.
    tap_key(regular_key);
    VERIFY_AND_CLEAR(driver);

    // Release mod-tap key.
    EXPECT_REPORT(driver, (KC_P));
    EXPECT_REPORT(driver, (KC_P, KC_A));
    EXPECT_REPORT(driver, (KC_P));
    EXPECT_EMPTY_REPORT(driver);
    mod_tap_key.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);
}

TEST_F(ChordalHoldDefault, chord_rolled_press_settled_as_tap) {
    TestDriver driver;
    InSequence s;
    // Mod-tap key on the left hand.
    auto mod_tap_key = KeymapKey(0, 1, 0, SFT_T(KC_P));
    // Regular key on the right hand.
    auto regular_key = KeymapKey(0, MATRIX_COLS - 1, 0, KC_A);

    set_keymap({mod_tap_key, regular_key});

    // Press mod-tap key and regular key.
    EXPECT_NO_REPORT(driver);
    mod_tap_key.press();
    run_one_scan_loop();
    regular_key.press();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    // Release mod-tap key.
    EXPECT_REPORT(driver, (KC_P));
    EXPECT_REPORT(driver, (KC_P, KC_A));
    EXPECT_REPORT(driver, (KC_A));
    mod_tap_key.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    // Release regular key.
    EXPECT_EMPTY_REPORT(driver);
    regular_key.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);
}

TEST_F(ChordalHoldDefault, non_chord_with_mod_tap_settled_as_tap) {
    TestDriver driver;
    InSequence s;
    // Mod-tap key and regular key both on the left hand.
    auto mod_tap_key = KeymapKey(0, 1, 0, SFT_T(KC_P));
    auto regular_key = KeymapKey(0, 2, 0, KC_A);

    set_keymap({mod_tap_key, regular_key});

    // Press mod-tap-hold key.
    EXPECT_NO_REPORT(driver);
    mod_tap_key.press();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    // Press regular key.
    EXPECT_REPORT(driver, (KC_P));
    EXPECT_REPORT(driver, (KC_P, KC_A));
    regular_key.press();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    // Release regular key.
    EXPECT_REPORT(driver, (KC_P));
    regular_key.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    // Release mod-tap-hold key.
    EXPECT_EMPTY_REPORT(driver);
    mod_tap_key.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);
}

TEST_F(ChordalHoldDefault, tap_mod_tap_key) {
    TestDriver driver;
    InSequence s;
    auto       mod_tap_key = KeymapKey(0, 1, 0, SFT_T(KC_P));

    set_keymap({mod_tap_key});

    EXPECT_NO_REPORT(driver);
    mod_tap_key.press();
    idle_for(TAPPING_TERM - 1);
    VERIFY_AND_CLEAR(driver);

    EXPECT_REPORT(driver, (KC_P));
    EXPECT_EMPTY_REPORT(driver);
    mod_tap_key.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);
}

TEST_F(ChordalHoldDefault, hold_mod_tap_key) {
    TestDriver driver;
    InSequence s;
    auto       mod_tap_key = KeymapKey(0, 1, 0, SFT_T(KC_P));

    set_keymap({mod_tap_key});

    EXPECT_REPORT(driver, (KC_LEFT_SHIFT));
    mod_tap_key.press();
    idle_for(TAPPING_TERM + 1);
    VERIFY_AND_CLEAR(driver);

    EXPECT_EMPTY_REPORT(driver);
    mod_tap_key.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);
}

TEST_F(ChordalHoldDefault, two_mod_taps_same_hand_hold_til_timeout) {
    TestDriver driver;
    InSequence s;
    auto       mod_tap_key1 = KeymapKey(0, MATRIX_COLS - 2, 0, RCTL_T(KC_A));
    auto       mod_tap_key2 = KeymapKey(0, MATRIX_COLS - 1, 0, RSFT_T(KC_B));

    set_keymap({mod_tap_key1, mod_tap_key2});

    // Press mod-tap keys.
    EXPECT_NO_REPORT(driver);
    mod_tap_key1.press();
    run_one_scan_loop();
    mod_tap_key2.press();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    // Continue holding til the tapping term.
    EXPECT_REPORT(driver, (KC_RIGHT_CTRL));
    EXPECT_REPORT(driver, (KC_RIGHT_CTRL, KC_RIGHT_SHIFT));
    idle_for(TAPPING_TERM);
    VERIFY_AND_CLEAR(driver);

    // Release mod-tap keys.
    EXPECT_REPORT(driver, (KC_RIGHT_SHIFT));
    mod_tap_key1.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    EXPECT_EMPTY_REPORT(driver);
    mod_tap_key2.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);
}

TEST_F(ChordalHoldDefault, three_mod_taps_same_hand_streak_roll) {
    TestDriver driver;
    InSequence s;
    auto       mod_tap_key1 = KeymapKey(0, 1, 0, SFT_T(KC_A));
    auto       mod_tap_key2 = KeymapKey(0, 2, 0, CTL_T(KC_B));
    auto       mod_tap_key3 = KeymapKey(0, 3, 0, RSFT_T(KC_C));

    set_keymap({mod_tap_key1, mod_tap_key2, mod_tap_key3});

    // Press mod-tap keys.
    EXPECT_NO_REPORT(driver);
    mod_tap_key1.press();
    run_one_scan_loop();
    mod_tap_key2.press();
    run_one_scan_loop();
    mod_tap_key3.press();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    // Release keys 1, 2, 3.
    //
    // NOTE: The correct order of events should be
    // EXPECT_REPORT(driver, (KC_A, KC_B, KC_C));
    // EXPECT_REPORT(driver, (KC_B, KC_C));
    // EXPECT_REPORT(driver, (KC_C));
    // EXPECT_EMPTY_REPORT(driver);
    //
    // However, due to a workaround for https://github.com/tmk/tmk_keyboard/issues/60,
    // the events are processed out of order, with the first two keys released
    // before pressing KC_C.
    EXPECT_REPORT(driver, (KC_A));
    EXPECT_REPORT(driver, (KC_A, KC_B));
    EXPECT_REPORT(driver, (KC_B));
    EXPECT_EMPTY_REPORT(driver);
    EXPECT_REPORT(driver, (KC_C));
    EXPECT_EMPTY_REPORT(driver);
    mod_tap_key1.release();
    run_one_scan_loop();
    mod_tap_key2.release();
    run_one_scan_loop();
    mod_tap_key3.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);
}

// Test the following input sequence:
// 1. Press LGUI_T(KC_A).
// 2. Tap RCTL_T(KC_K) (rhs).
// 3. Tap LCTL_T(KC_D).
// 4. Release LGUI_T(KC_A).
// 5. Press RCTL_T(KC_K), hold it past the tapping term, then release it.
TEST_F(ChordalHoldDefault, queued_opposite_hand_mod_tap_tap_flushed_by_same_hand_mod_tap_releases_and_cleans_up) {
    TestDriver driver;
    InSequence s;
    auto       mt_a = KeymapKey(0, 1, 0, LGUI_T(KC_A)); // Left hand.
    auto       mt_d = KeymapKey(0, 3, 0, LCTL_T(KC_D)); // Left hand.
    auto       mt_k = KeymapKey(0, 7, 0, RCTL_T(KC_K)); // Right hand.
    set_keymap({mt_a, mt_d, mt_k});

    EXPECT_NO_REPORT(driver);
    mt_a.press();
    idle_for(10);
    mt_k.press();
    idle_for(10);
    mt_k.release();
    idle_for(10);
    mt_d.press();
    idle_for(10);
    VERIFY_AND_CLEAR(driver);

    EXPECT_REPORT(driver, (KC_A));
    EXPECT_REPORT(driver, (KC_A, KC_K));
    EXPECT_REPORT(driver, (KC_A));
    EXPECT_REPORT(driver, (KC_A, KC_D));
    EXPECT_REPORT(driver, (KC_A));
    mt_d.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    idle_for(10);
    EXPECT_EMPTY_REPORT(driver);
    mt_a.release();
    idle_for(TAPPING_TERM);
    EXPECT_EQ(get_mods(), 0);
    VERIFY_AND_CLEAR(driver);

    // Holding and releasing RCTL_T(KC_K) cleanly presses and releases. This
    // tests for a stale entry in registered_taps.
    EXPECT_REPORT(driver, (KC_RCTL));
    mt_k.press();
    idle_for(TAPPING_TERM + 1);
    VERIFY_AND_CLEAR(driver);

    EXPECT_EMPTY_REPORT(driver);
    mt_k.release();
    run_one_scan_loop();
    EXPECT_EQ(get_mods(), 0);
    VERIFY_AND_CLEAR(driver);
}

// Same scenario as above with an opposite-hand Layer-Tap key LT(1, KC_K).
TEST_F(ChordalHoldDefault, queued_opposite_hand_layer_tap_tap_flushed_by_same_hand_mod_tap_releases_and_cleans_up) {
    TestDriver driver;
    InSequence s;
    auto       mt_a   = KeymapKey(0, 1, 0, LGUI_T(KC_A)); // Left hand.
    auto       mt_d   = KeymapKey(0, 3, 0, LCTL_T(KC_D)); // Left hand.
    auto       lt_k   = KeymapKey(0, 7, 0, LT(1, KC_K));  // Right hand.
    auto       trns_k = KeymapKey(1, 7, 0, KC_TRNS);
    set_keymap({mt_a, mt_d, lt_k, trns_k});

    EXPECT_NO_REPORT(driver);
    mt_a.press();
    idle_for(10);
    lt_k.press();
    idle_for(10);
    lt_k.release();
    idle_for(10);
    mt_d.press();
    idle_for(10);
    VERIFY_AND_CLEAR(driver);

    EXPECT_REPORT(driver, (KC_A));
    EXPECT_REPORT(driver, (KC_A, KC_K));
    EXPECT_REPORT(driver, (KC_A));
    EXPECT_REPORT(driver, (KC_A, KC_D));
    EXPECT_REPORT(driver, (KC_A));
    mt_d.release();
    run_one_scan_loop();
    EXPECT_EQ(layer_state, 0);
    VERIFY_AND_CLEAR(driver);

    idle_for(10);
    EXPECT_EMPTY_REPORT(driver);
    mt_a.release();
    idle_for(TAPPING_TERM);
    EXPECT_EQ(layer_state, 0);
    VERIFY_AND_CLEAR(driver);

    // Holding and releasing LT(1, KC_K) cleanly turns layer 1 on and off. This
    // tests for a stale entry in registered_taps.
    EXPECT_NO_REPORT(driver);
    lt_k.press();
    idle_for(TAPPING_TERM + 1);
    EXPECT_EQ(layer_state, 1 << 1);
    lt_k.release();
    run_one_scan_loop();
    EXPECT_EQ(layer_state, 0); // Back on the base layer.
    VERIFY_AND_CLEAR(driver);
}

// Test that a press delivered by the Chordal Hold tap flush clears weak mods.
TEST_F(ChordalHoldDefault, queued_press_clear_weak_shift) {
    TestDriver driver;
    InSequence s;
    auto       mt_d        = KeymapKey(0, 2, 0, LCTL_T(KC_D));
    auto       mt_f        = KeymapKey(0, 3, 0, LSFT_T(KC_F));
    auto       shifted_key = KeymapKey(0, 5, 0, S(KC_1));
    auto       key_j       = KeymapKey(0, 6, 0, KC_J);

    set_keymap({mt_d, mt_f, shifted_key, key_j});

    EXPECT_NO_REPORT(driver);
    mt_d.press();
    idle_for(10);
    shifted_key.press();
    idle_for(10);
    key_j.press();
    idle_for(10);
    mt_f.press();
    idle_for(10);
    VERIFY_AND_CLEAR(driver);

    EXPECT_REPORT(driver, (KC_D));
    EXPECT_REPORT(driver, (KC_LSFT, KC_D));
    EXPECT_REPORT(driver, (KC_LSFT, KC_D, KC_1));
    EXPECT_REPORT(driver, (KC_D, KC_1, KC_J));
    EXPECT_REPORT(driver, (KC_D, KC_1, KC_J, KC_F));
    EXPECT_REPORT(driver, (KC_D, KC_1, KC_J));
    mt_f.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    EXPECT_REPORT(driver, (KC_D, KC_1));
    key_j.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    EXPECT_REPORT(driver, (KC_D));
    shifted_key.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    EXPECT_EMPTY_REPORT(driver);
    mt_d.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);
    EXPECT_EQ(get_mods(), 0);
    EXPECT_EQ(get_weak_mods(), 0);
}

// When a promoted tap-hold key settles as tapped via Chordal Hold while weak
// shift from an earlier queued S(KC_1) is still active, clear the weak shift.
TEST_F(ChordalHoldDefault, same_hand_settlement_clear_weak_shift) {
    TestDriver driver;
    InSequence s;
    auto       shifted_key = KeymapKey(0, 1, 0, S(KC_1));
    auto       mt_d        = KeymapKey(0, 2, 0, LCTL_T(KC_D));
    auto       mt_f        = KeymapKey(0, 3, 0, LSFT_T(KC_F));
    auto       key_f       = KeymapKey(0, 4, 0, KC_F);
    auto       mt_l        = KeymapKey(0, 8, 0, RALT_T(KC_L));

    set_keymap({shifted_key, mt_d, mt_f, key_f, mt_l});

    EXPECT_NO_REPORT(driver);
    mt_l.press();
    idle_for(10);
    shifted_key.press();
    idle_for(10);
    mt_d.press();
    idle_for(10);
    mt_f.press();
    idle_for(10);
    VERIFY_AND_CLEAR(driver);

    EXPECT_REPORT(driver, (KC_L));
    EXPECT_REPORT(driver, (KC_LSFT, KC_L));
    EXPECT_REPORT(driver, (KC_LSFT, KC_L, KC_1));
    mt_l.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    EXPECT_REPORT(driver, (KC_L, KC_1, KC_D));
    EXPECT_REPORT(driver, (KC_L, KC_1, KC_D, KC_F));
    EXPECT_REPORT(driver, (KC_1, KC_D, KC_F));
    EXPECT_REPORT(driver, (KC_1, KC_D));
    mt_f.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    EXPECT_REPORT(driver, (KC_1));
    mt_d.release();
    run_one_scan_loop();
    EXPECT_EMPTY_REPORT(driver);
    shifted_key.release();
    idle_for(TAPPING_TERM + 1);
    EXPECT_EQ(get_mods(), 0);
    EXPECT_EQ(get_weak_mods(), 0);
    VERIFY_AND_CLEAR(driver);

    // In the following, a same-hand regular press KC_F settles promoted
    // LCTL_T(KC_D) as unshifted 'd'.
    EXPECT_NO_REPORT(driver);
    mt_l.press();
    idle_for(10);
    shifted_key.press();
    idle_for(10);
    mt_d.press();
    idle_for(10);
    key_f.press();
    idle_for(10);
    VERIFY_AND_CLEAR(driver);

    EXPECT_REPORT(driver, (KC_L));
    EXPECT_REPORT(driver, (KC_LSFT, KC_L));
    EXPECT_REPORT(driver, (KC_LSFT, KC_L, KC_1));
    EXPECT_REPORT(driver, (KC_L, KC_1, KC_D));
    EXPECT_REPORT(driver, (KC_L, KC_1, KC_D, KC_F));
    EXPECT_REPORT(driver, (KC_1, KC_D, KC_F));
    mt_l.release();
    idle_for(2);
    VERIFY_AND_CLEAR(driver);

    EXPECT_REPORT(driver, (KC_1, KC_D));
    key_f.release();
    run_one_scan_loop();
    EXPECT_REPORT(driver, (KC_1));
    mt_d.release();
    run_one_scan_loop();
    EXPECT_EMPTY_REPORT(driver);
    shifted_key.release();
    idle_for(TAPPING_TERM + 1);
    EXPECT_EQ(get_mods(), 0);
    EXPECT_EQ(get_weak_mods(), 0);
    VERIFY_AND_CLEAR(driver);
}

TEST_F(ChordalHoldDefault, tap_regular_key_while_layer_tap_key_is_held) {
    TestDriver driver;
    InSequence s;
    auto       layer_tap_hold_key = KeymapKey(0, 1, 0, LT(1, KC_P));
    auto       regular_key        = KeymapKey(0, MATRIX_COLS - 1, 0, KC_A);
    auto       layer_key          = KeymapKey(1, MATRIX_COLS - 1, 0, KC_B);

    set_keymap({layer_tap_hold_key, regular_key, layer_key});

    EXPECT_NO_REPORT(driver);
    layer_tap_hold_key.press(); // Press layer-tap-hold key.
    run_one_scan_loop();
    regular_key.press(); // Press regular key.
    run_one_scan_loop();
    regular_key.release(); // Release regular key.
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    EXPECT_REPORT(driver, (KC_P));
    EXPECT_REPORT(driver, (KC_P, KC_A));
    EXPECT_REPORT(driver, (KC_P));
    EXPECT_EMPTY_REPORT(driver);
    layer_tap_hold_key.release(); // Release layer-tap-hold key.
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);
}

// Test that a tap-hold key placed at matrix position (0, 0) correctly releases
// when settled as a tap by Chordal Hold.
TEST_F(ChordalHoldDefault, tap_at_matrix_0_0_release) {
    TestDriver driver;
    InSequence s;
    // Mod-tap key and regular key both on the left hand.
    auto mod_tap_key = KeymapKey(0, 0, 0, SFT_T(KC_P));
    auto regular_key = KeymapKey(0, 1, 0, KC_A);

    set_keymap({mod_tap_key, regular_key});

    // Press mod-tap key.
    EXPECT_NO_REPORT(driver);
    mod_tap_key.press();
    idle_for(10);
    VERIFY_AND_CLEAR(driver);

    // Press regular key (same hand non-chord settles mod-tap key as tap).
    EXPECT_REPORT(driver, (KC_P));
    EXPECT_REPORT(driver, (KC_P, KC_A));
    regular_key.press();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    // Release regular key.
    EXPECT_REPORT(driver, (KC_P));
    regular_key.release();
    idle_for(10);
    VERIFY_AND_CLEAR(driver);

    // Release mod-tap key.
    EXPECT_EMPTY_REPORT(driver);
    mod_tap_key.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);
}
