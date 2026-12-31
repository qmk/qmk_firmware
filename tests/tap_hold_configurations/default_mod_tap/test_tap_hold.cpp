/* Copyright 2021 Stefan Kerkmann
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
using testing::AnyNumber;
using testing::AnyOf;
using testing::AtMost;
using testing::InSequence;

class DefaultTapHold : public TestFixture {};

TEST_F(DefaultTapHold, tap_regular_key_while_mod_tap_key_is_held) {
    TestDriver driver;
    InSequence s;
    auto       mod_tap_hold_key = KeymapKey(0, 1, 0, SFT_T(KC_P));
    auto       regular_key      = KeymapKey(0, 2, 0, KC_A);

    set_keymap({mod_tap_hold_key, regular_key});

    /* Press mod-tap-hold key. */
    EXPECT_NO_REPORT(driver);
    mod_tap_hold_key.press();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    /* Press regular key. */
    EXPECT_NO_REPORT(driver);
    regular_key.press();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    /* Release regular key. */
    EXPECT_NO_REPORT(driver);
    regular_key.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    /* Release mod-tap-hold key. */
    EXPECT_REPORT(driver, (KC_P));
    EXPECT_REPORT(driver, (KC_P, KC_A));
    EXPECT_REPORT(driver, (KC_P));
    EXPECT_EMPTY_REPORT(driver);
    mod_tap_hold_key.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    /* Idle for tapping term of mod tap hold key. */
    idle_for(TAPPING_TERM - 3);
    VERIFY_AND_CLEAR(driver);
}

TEST_F(DefaultTapHold, tap_a_mod_tap_key_while_another_mod_tap_key_is_held) {
    TestDriver driver;
    InSequence s;
    auto       first_mod_tap_hold_key  = KeymapKey(0, 1, 0, SFT_T(KC_P));
    auto       second_mod_tap_hold_key = KeymapKey(0, 2, 0, RSFT_T(KC_A));

    set_keymap({first_mod_tap_hold_key, second_mod_tap_hold_key});

    /* Press first mod-tap-hold key */
    EXPECT_NO_REPORT(driver);
    first_mod_tap_hold_key.press();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    /* Press second tap-hold key */
    EXPECT_NO_REPORT(driver);
    second_mod_tap_hold_key.press();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    /* Release second tap-hold key */
    EXPECT_NO_REPORT(driver);
    second_mod_tap_hold_key.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    /* Release first mod-tap-hold key */
    EXPECT_REPORT(driver, (KC_P));
    EXPECT_REPORT(driver, (KC_P, KC_A));
    EXPECT_REPORT(driver, (KC_P));
    EXPECT_EMPTY_REPORT(driver);
    first_mod_tap_hold_key.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);
}

TEST_F(DefaultTapHold, tap_regular_key_while_layer_tap_key_is_held) {
    TestDriver driver;
    InSequence s;
    auto       layer_tap_hold_key = KeymapKey(0, 1, 0, LT(1, KC_P));
    auto       regular_key        = KeymapKey(0, 2, 0, KC_A);
    auto       layer_key          = KeymapKey(1, 2, 0, KC_B);

    set_keymap({layer_tap_hold_key, regular_key, layer_key});

    /* Press layer-tap-hold key */
    EXPECT_NO_REPORT(driver);
    layer_tap_hold_key.press();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    /* Press regular key */
    EXPECT_NO_REPORT(driver);
    regular_key.press();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    /* Release regular key */
    EXPECT_NO_REPORT(driver);
    regular_key.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    /* Release layer-tap-hold key */
    EXPECT_REPORT(driver, (KC_P));
    EXPECT_REPORT(driver, (KC_P, KC_A));
    EXPECT_REPORT(driver, (KC_P));
    EXPECT_EMPTY_REPORT(driver);
    layer_tap_hold_key.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);
}

TEST_F(DefaultTapHold, tap_mod_tap_hold_key_two_times) {
    TestDriver driver;
    InSequence s;
    auto       mod_tap_hold_key = KeymapKey(0, 1, 0, SFT_T(KC_P));

    set_keymap({mod_tap_hold_key});

    /* Press mod-tap-hold key. */
    EXPECT_NO_REPORT(driver);
    mod_tap_hold_key.press();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    /* Release mod-tap-hold key. */
    EXPECT_REPORT(driver, (KC_P));
    EXPECT_EMPTY_REPORT(driver);
    mod_tap_hold_key.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    /* Press mod-tap-hold key again. */
    EXPECT_REPORT(driver, (KC_P));
    mod_tap_hold_key.press();
    idle_for(TAPPING_TERM);
    VERIFY_AND_CLEAR(driver);

    /* Release mod-tap-hold key. */
    EXPECT_EMPTY_REPORT(driver);
    mod_tap_hold_key.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);
}

TEST_F(DefaultTapHold, tap_mod_tap_hold_key_twice_and_hold_on_second_time) {
    TestDriver driver;
    InSequence s;
    auto       mod_tap_hold_key = KeymapKey(0, 1, 0, SFT_T(KC_P));

    set_keymap({mod_tap_hold_key});

    /* Press mod-tap-hold key. */
    EXPECT_NO_REPORT(driver);
    mod_tap_hold_key.press();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    /* Release mod-tap-hold key. */
    EXPECT_REPORT(driver, (KC_P));
    EXPECT_EMPTY_REPORT(driver);
    mod_tap_hold_key.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    /* Press mod-tap-hold key again. */
    EXPECT_REPORT(driver, (KC_P));
    mod_tap_hold_key.press();
    idle_for(TAPPING_TERM);
    VERIFY_AND_CLEAR(driver);

    /* Release mod-tap-hold key. */
    EXPECT_EMPTY_REPORT(driver);
    mod_tap_hold_key.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);
}

TEST_F(DefaultTapHold, tap_and_hold_mod_tap_hold_key) {
    TestDriver driver;
    InSequence s;
    auto       mod_tap_hold_key = KeymapKey(0, 1, 0, SFT_T(KC_P));

    set_keymap({mod_tap_hold_key});

    /* Press mod-tap-hold key. */
    EXPECT_REPORT(driver, (KC_LEFT_SHIFT));
    mod_tap_hold_key.press();
    idle_for(TAPPING_TERM + 1);
    VERIFY_AND_CLEAR(driver);

    /* Release mod-tap-hold key. */
    EXPECT_EMPTY_REPORT(driver);
    mod_tap_hold_key.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);
}

// Release of a modifier-only key is retained while a mod-tap is unsettled. In
// "KC_MEH down, LCTL_T(KC_A) down, KC_MEH up, LCTL_T(KC_A) up", nothing is sent
// when KC_MEH is released; the tap of LCTL_T(KC_A) is typed with Meh still held
// (Ctrl+Shift+Alt+A).
TEST_F(DefaultTapHold, modifier_release_is_retained_while_mt_is_unsettled) {
    TestDriver driver;
    InSequence s;
    auto       meh_key     = KeymapKey(0, 4, 3, KC_MEH);
    auto       mod_tap_key = KeymapKey(0, 0, 1, LCTL_T(KC_A));
    set_keymap({meh_key, mod_tap_key});

    EXPECT_REPORT(driver, (KC_LCTL, KC_LSFT, KC_LALT));
    meh_key.press();
    run_one_scan_loop();
    EXPECT_EQ(get_mods(), MOD_BIT_LCTRL | MOD_BIT_LSHIFT | MOD_BIT_LALT);
    VERIFY_AND_CLEAR(driver);

    EXPECT_NO_REPORT(driver);
    mod_tap_key.press();
    idle_for(10);
    meh_key.release();
    idle_for(10);
    // Meh is retained even though KC_MEH was released.
    EXPECT_EQ(get_mods(), MOD_BIT_LCTRL | MOD_BIT_LSHIFT | MOD_BIT_LALT);
    VERIFY_AND_CLEAR(driver);

    EXPECT_REPORT(driver, (KC_LCTL, KC_LSFT, KC_LALT, KC_A));
    EXPECT_REPORT(driver, (KC_A));
    EXPECT_EMPTY_REPORT(driver);
    mod_tap_key.release();
    run_one_scan_loop();
    EXPECT_EQ(get_mods(), 0);
    VERIFY_AND_CLEAR(driver);
}

// Release of a (non-modifier) key is forwarded while a mod-tap is unsettled. In
// "S(KC_1) down, LCTL_T(KC_A) down, S(KC_1) up, LCTL_T(KC_A) up", the "!" is
// released as soon as its key is, so it cannot auto-repeat on the host, and the
// mod-tap key is tapped afterwards.
TEST_F(DefaultTapHold, key_release_is_forwarded_while_mt_is_unsettled) {
    TestDriver driver;
    InSequence s;
    auto       shifted_key = KeymapKey(0, 1, 0, S(KC_1));
    auto       mod_tap_key = KeymapKey(0, 0, 1, LCTL_T(KC_A));
    set_keymap({shifted_key, mod_tap_key});

    EXPECT_REPORT(driver, (KC_LSFT));
    EXPECT_REPORT(driver, (KC_LSFT, KC_1));
    shifted_key.press();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    EXPECT_NO_REPORT(driver);
    mod_tap_key.press();
    idle_for(10);
    VERIFY_AND_CLEAR(driver);

    // shifted_key release is sent immediately.
    EXPECT_REPORT(driver, (KC_LSFT)).Times(AtMost(1));
    EXPECT_EMPTY_REPORT(driver);
    shifted_key.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    EXPECT_REPORT(driver, (KC_A));
    EXPECT_EMPTY_REPORT(driver);
    idle_for(10);
    mod_tap_key.release();
    run_one_scan_loop();
    EXPECT_EQ(get_mods(), 0);
    VERIFY_AND_CLEAR(driver);
}

TEST_F(DefaultTapHold, queued_press_clear_weak_shift) {
    TestDriver driver;
    InSequence s;
    auto       mt_d        = KeymapKey(0, 2, 0, LCTL_T(KC_D));
    auto       shifted_key = KeymapKey(0, 5, 0, S(KC_1));
    auto       key_a       = KeymapKey(0, 0, 0, KC_A);

    set_keymap({mt_d, shifted_key, key_a});

    EXPECT_NO_REPORT(driver);
    mt_d.press();
    idle_for(10);
    shifted_key.press();
    idle_for(10);
    key_a.press();
    idle_for(10);
    VERIFY_AND_CLEAR(driver);

    // LCTL_T(KC_D) up -> taps 'd', delivers S(KC_1) down (Shift+'1'), clears
    // weak Shift before delivering KC_A down (unshifted 'a'), then releases 'd'
    EXPECT_REPORT(driver, (KC_D));
    EXPECT_REPORT(driver, (KC_LSFT, KC_D));
    EXPECT_REPORT(driver, (KC_LSFT, KC_D, KC_1));
    EXPECT_REPORT(driver, (KC_D, KC_1, KC_A));
    EXPECT_REPORT(driver, (KC_1, KC_A));
    mt_d.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    EXPECT_REPORT(driver, (KC_A));
    shifted_key.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    EXPECT_EMPTY_REPORT(driver);
    key_a.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);
    EXPECT_EQ(get_mods(), 0);
    EXPECT_EQ(get_weak_mods(), 0);
}

// Weak mods clearing covers every weak modifier, not only Shift.
TEST_F(DefaultTapHold, queued_press_clear_weak_alt) {
    TestDriver driver;
    InSequence s;
    auto       mt_d    = KeymapKey(0, 2, 0, LCTL_T(KC_D));
    auto       alt_key = KeymapKey(0, 5, 0, A(KC_1));
    auto       key_a   = KeymapKey(0, 0, 0, KC_A);

    set_keymap({mt_d, alt_key, key_a});

    EXPECT_NO_REPORT(driver);
    mt_d.press();
    idle_for(10);
    alt_key.press();
    idle_for(10);
    key_a.press();
    idle_for(10);
    VERIFY_AND_CLEAR(driver);

    EXPECT_REPORT(driver, (KC_D));
    EXPECT_REPORT(driver, (KC_LALT, KC_D));
    EXPECT_REPORT(driver, (KC_LALT, KC_D, KC_1));
    EXPECT_REPORT(driver, (KC_D, KC_1, KC_A));
    EXPECT_REPORT(driver, (KC_1, KC_A));
    mt_d.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    EXPECT_REPORT(driver, (KC_A));
    alt_key.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    EXPECT_EMPTY_REPORT(driver);
    key_a.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);
    EXPECT_EQ(get_mods(), 0);
    EXPECT_EQ(get_weak_mods(), 0);
}

TEST_F(DefaultTapHold, queue_drain_on_timeout_clear_weak_shift) {
    TestDriver driver;
    InSequence s;
    auto       mt_d        = KeymapKey(0, 2, 0, LCTL_T(KC_D));
    auto       shifted_key = KeymapKey(0, 5, 0, S(KC_1));
    auto       key_a       = KeymapKey(0, 0, 0, KC_A);

    set_keymap({mt_d, shifted_key, key_a});

    EXPECT_NO_REPORT(driver);
    mt_d.press();
    idle_for(10);
    shifted_key.press();
    idle_for(10);
    key_a.press();
    idle_for(10);
    VERIFY_AND_CLEAR(driver);

    EXPECT_REPORT(driver, (KC_LCTL));
    EXPECT_REPORT(driver, (KC_LCTL, KC_LSFT));
    EXPECT_REPORT(driver, (KC_LCTL, KC_LSFT, KC_1));
    EXPECT_REPORT(driver, (KC_LCTL, KC_1, KC_A));
    idle_for(TAPPING_TERM);
    VERIFY_AND_CLEAR(driver);

    EXPECT_REPORT(driver, (KC_LCTL, KC_A));
    shifted_key.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    EXPECT_REPORT(driver, (KC_LCTL));
    key_a.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    EXPECT_EMPTY_REPORT(driver);
    mt_d.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);
    EXPECT_EQ(get_mods(), 0);
    EXPECT_EQ(get_weak_mods(), 0);
}

// Tests holding a Layer-Tap key LT(1, KC_SPC) and quickly rolling from a
// shifted keycode (KC_PLUS = LSFT(KC_EQL)) to an unshifted keycode sharing the
// same basic keycode (KC_EQL) within TAPPING_TERM. When LT settles as a hold,
// the queued presses drain; weak mods from KC_PLUS must not leak onto KC_EQL.
// (Issue #17569) Expects "+=".
TEST_F(DefaultTapHold, layer_tap_rolled_shifted_to_unshifted) {
    TestDriver driver;
    KeymapKey  l0_lt(0, 1, 0, LT(1, KC_SPC));
    KeymapKey  l0_a(0, 2, 0, KC_A);
    KeymapKey  l0_b(0, 3, 0, KC_B);
    KeymapKey  l1_trns(1, 1, 0, KC_TRNS);
    KeymapKey  l1_plus(1, 2, 0, KC_PLUS);
    KeymapKey  l1_eql(1, 3, 0, KC_EQL);
    set_keymap({l0_lt, l0_a, l0_b, l1_trns, l1_plus, l1_eql});

    // Allow any number of empty or modifier-only reports.
    EXPECT_CALL(driver, send_keyboard_mock(AnyOf(KeyboardReport(), KeyboardReport(KC_LSFT)))).Times(AnyNumber());

    { // Expect: "+", then "=".
        InSequence s;
        EXPECT_REPORT(driver, (KC_LSFT, KC_EQL));
        EXPECT_REPORT(driver, (KC_EQL));
    }

    l0_lt.press();
    idle_for(10);
    l1_plus.press();
    idle_for(10);
    l1_eql.press();
    idle_for(10);
    l1_plus.release();
    idle_for(10);
    l1_eql.release();
    idle_for(TAPPING_TERM);
    l0_lt.release();
    run_one_scan_loop();

    VERIFY_AND_CLEAR(driver);
    EXPECT_EQ(get_mods(), 0);
    EXPECT_EQ(get_weak_mods(), 0);
}

// Tests tapping LCTL_T(KC_A), rolling into a shifted key KC_RPRN (LSFT(KC_0)),
// and then tapping a second Mod-Tap key LALT_T(KC_B) while KC_RPRN is still
// held. LALT_T(KC_B) settles as a tap on its release event; weak mods must be
// cleared for the synthesized tap press. Expects "a)b", not "a)B".
TEST_F(DefaultTapHold, second_mod_tap_tapped_while_shifted_key_held) {
    TestDriver driver;
    KeymapKey  mt_a(0, 1, 0, LCTL_T(KC_A));
    KeymapKey  key_rprn(0, 2, 0, KC_RPRN);
    KeymapKey  mt_b(0, 3, 0, LALT_T(KC_B));
    set_keymap({mt_a, key_rprn, mt_b});

    { // Expect: "a", ")" (while a held), then unshifted "b" while ) held.
        InSequence s;
        EXPECT_REPORT(driver, (KC_A));
        EXPECT_REPORT(driver, (KC_LSFT, KC_A));
        EXPECT_REPORT(driver, (KC_LSFT, KC_A, KC_0));
        EXPECT_REPORT(driver, (KC_LSFT, KC_0));
        EXPECT_REPORT(driver, (KC_0, KC_B));
        EXPECT_REPORT(driver, (KC_0));
        EXPECT_EMPTY_REPORT(driver);
    }

    mt_a.press();
    idle_for(10);
    key_rprn.press();
    idle_for(10);
    mt_b.press();
    idle_for(10);
    mt_a.release();
    idle_for(10);
    mt_b.release();
    idle_for(10);
    key_rprn.release();
    run_one_scan_loop();

    VERIFY_AND_CLEAR(driver);
    EXPECT_EQ(get_mods(), 0);
    EXPECT_EQ(get_weak_mods(), 0);
}

TEST_F(DefaultTapHold, deferred_settlement_and_release_clear_weak_shift) {
    TestDriver driver;
    InSequence s;
    auto       mt_s        = KeymapKey(0, 1, 0, LALT_T(KC_S));
    auto       mt_d        = KeymapKey(0, 2, 0, LCTL_T(KC_D));
    auto       key_f       = KeymapKey(0, 3, 0, KC_F);
    auto       shifted_key = KeymapKey(0, 5, 0, S(KC_1));

    set_keymap({mt_s, mt_d, key_f, shifted_key});

    // Hold timeout of promoted LCTL_T(KC_D) clears weak Shift from S(KC_1).
    EXPECT_NO_REPORT(driver);
    mt_s.press();
    idle_for(10);
    shifted_key.press();
    idle_for(10);
    mt_d.press();
    idle_for(10);
    VERIFY_AND_CLEAR(driver);

    EXPECT_REPORT(driver, (KC_S));
    EXPECT_REPORT(driver, (KC_LSFT, KC_S));
    EXPECT_REPORT(driver, (KC_LSFT, KC_S, KC_1));
    EXPECT_REPORT(driver, (KC_LSFT, KC_1));
    mt_s.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    EXPECT_REPORT(driver, (KC_LCTL, KC_1));
    idle_for(TAPPING_TERM);
    VERIFY_AND_CLEAR(driver);

    EXPECT_REPORT(driver, (KC_LCTL));
    shifted_key.release();
    run_one_scan_loop();
    EXPECT_EMPTY_REPORT(driver);
    mt_d.release();
    idle_for(TAPPING_TERM + 1);
    EXPECT_EQ(get_mods(), 0);
    EXPECT_EQ(get_weak_mods(), 0);
    VERIFY_AND_CLEAR(driver);

    // waiting_buffer_scan_tap() tap press of LCTL_T(KC_D) clears weak shift.
    EXPECT_NO_REPORT(driver);
    mt_s.press();
    idle_for(10);
    shifted_key.press();
    idle_for(10);
    mt_d.press();
    idle_for(10);
    mt_d.release();
    idle_for(10);
    VERIFY_AND_CLEAR(driver);

    EXPECT_REPORT(driver, (KC_S));
    EXPECT_REPORT(driver, (KC_LSFT, KC_S));
    EXPECT_REPORT(driver, (KC_LSFT, KC_S, KC_1));
    EXPECT_REPORT(driver, (KC_S, KC_1, KC_D));
    EXPECT_REPORT(driver, (KC_S, KC_1));
    EXPECT_REPORT(driver, (KC_1));
    mt_s.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    EXPECT_EMPTY_REPORT(driver);
    shifted_key.release();
    idle_for(TAPPING_TERM + 1);
    EXPECT_EQ(get_mods(), 0);
    EXPECT_EQ(get_weak_mods(), 0);
    VERIFY_AND_CLEAR(driver);

    // Sequential tap of LCTL_T(KC_D) within QUICK_TAP_TERM clears weak shift.
    EXPECT_NO_REPORT(driver);
    mt_s.press();
    idle_for(10);
    mt_d.press();
    idle_for(10);
    shifted_key.press();
    idle_for(10);
    mt_d.release();
    idle_for(10);
    mt_d.press();
    idle_for(10);
    VERIFY_AND_CLEAR(driver);

    EXPECT_REPORT(driver, (KC_S));
    EXPECT_REPORT(driver, (KC_S, KC_D));
    EXPECT_REPORT(driver, (KC_LSFT, KC_S, KC_D));
    EXPECT_REPORT(driver, (KC_LSFT, KC_S, KC_D, KC_1));
    EXPECT_REPORT(driver, (KC_LSFT, KC_S, KC_1));
    EXPECT_REPORT(driver, (KC_S, KC_1, KC_D));
    EXPECT_REPORT(driver, (KC_1, KC_D));
    mt_s.release();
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

    // Regular key press in the "released" state clears weak shift.
    EXPECT_NO_REPORT(driver);
    mt_s.press();
    idle_for(10);
    mt_d.press();
    idle_for(10);
    mt_d.release();
    idle_for(10);
    shifted_key.press();
    idle_for(10);
    key_f.press();
    idle_for(10);
    VERIFY_AND_CLEAR(driver);

    EXPECT_REPORT(driver, (KC_S));
    EXPECT_REPORT(driver, (KC_S, KC_D));
    EXPECT_REPORT(driver, (KC_S));
    EXPECT_REPORT(driver, (KC_LSFT, KC_S));
    EXPECT_REPORT(driver, (KC_LSFT, KC_S, KC_1));
    EXPECT_REPORT(driver, (KC_S, KC_1, KC_F));
    EXPECT_REPORT(driver, (KC_1, KC_F));
    mt_s.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    EXPECT_REPORT(driver, (KC_1));
    key_f.release();
    run_one_scan_loop();
    EXPECT_EMPTY_REPORT(driver);
    shifted_key.release();
    idle_for(TAPPING_TERM + 1);
    EXPECT_EQ(get_mods(), 0);
    EXPECT_EQ(get_weak_mods(), 0);
    VERIFY_AND_CLEAR(driver);
}
