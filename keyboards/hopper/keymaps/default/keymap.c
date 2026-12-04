#include QMK_KEYBOARD_H
#include "keymap_swedish.h"

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
	 /*
	  * ┌───┬───┬───┬───┬───┬───┐	   ┌───┬───┬───┬───┬───┬───┐
	  * │Tab│ Q │ W │ E │ R │ T │	   │ Y │ U │ I │ O │ P │ [ │
	  * ├───┼───┼───┼───┼───┼───┤	   ├───┼───┼───┼───┼───┼───┤
	  * │Ctl│ A │ S │ D │ F │ G │	   │ H │ J │ K │ L │ ; │ ' │
	  * ├───┼───┼───┼───┼───┼───┤	   ├───┼───┼───┼───┼───┼───┤
	  *	    │ Z │ X │ C │ V │ B │	   │ N │ M │ , │ . │ / │
	  *	    ┴───┴───┴───┴───┴───┘	   └───┴───┴───┴───┴───┴
	  *			   ┌───┐				   ┌────┐
	  *			   │GUI├───┐		   ┌───┤RAlt│
	  *			   └───┤Del├────┐   ┌───┤Ent├────┘
	  *				   └───┤LAlt│  │Bsp ───┘
	  *					   └───┘   └───┘
	  */
	[0] = LAYOUT_split_3x6_3(
  //,-----------------------------------------------------.					,-----------------------------------------------------.
	   KC_TAB,  KC_Q,   KC_W,   KC_E,   KC_R,   KC_T,						 KC_Y,		KC_U,	KC_I,	KC_O,     KC_P,    KC_LBRC,
  //|--------+--------+--------+--------+--------+--------|					|--------+--------+--------+--------+--------+--------|
	  KC_LCTL,  KC_A,   LT(2,KC_S),  LT(6,KC_D), LT(3,KC_F), KC_G,			 KC_H,	LT(4,KC_J),	KC_K,	KC_L,   KC_SCLN,   KC_QUOT,
  //|--------+--------+--------+--------+--------+--------|					|--------+--------+--------+--------+--------+--------|
			MT(MOD_LCTL,KC_Z),LT(5,KC_X), KC_C,	KC_V,	KC_B,			     KC_N,	KC_M, KC_COMM,  KC_DOT, LT(9,KC_SLSH),
  //|--------+--------+--------+--------+--------+--------+--------|  |--------+--------+--------+--------+--------+--------+--------|
						  KC_LGUI,   MT(MOD_LSFT,KC_DEL),  KC_LALT,	        KC_BSPC, LT(7,KC_SPC),  KC_RALT
									  //`--------------------------'  `--------------------------'

  ),
// ColemakDH
	[1] = LAYOUT_split_3x6_3(
		KC_TAB, _______, _______,	 KC_F,		 KC_P,		 KC_B,			KC_J,  		KC_L,		KC_U,		KC_Y,		KC_SCLN, 	_______,
		KC_LCTL,_______, LT(2,KC_R), LT(6,KC_S), LT(3,KC_T), KC_G,	   		KC_M,  		LT(4,KC_N),	KC_E,		KC_I,		KC_O,	  	_______,
				_______, _______,	 _______,	 KC_D,		 KC_V,		   	KC_K,  		KC_H,		_______, 	_______,  	_______,
								_______, 	_______, 	_______,		  	_______,  	_______,  _______
	)
,
//navigate
	[2] = LAYOUT_split_3x6_3(
		XXXXXXX,  XXXXXXX,  XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,				KC_PGUP,	KC_HOME, KC_UP,	 KC_END,  XXXXXXX, XXXXXXX,
		KC_LCTL, 	KC_A,	KC_R,	KC_S,	KC_T,	KC_G,					KC_PGDN,	KC_LEFT, KC_DOWN,KC_RGHT, XXXXXXX, XXXXXXX,
				 XXXXXXX,  XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,				XXXXXXX,	MS_BTN4, XXXXXXX, MS_BTN5,  XXXXXXX,
								   _______,  _______, _______,				XXXXXXX,	XXXXXXX, _______
	),
// Symbols
	[3] = LAYOUT_split_3x6_3(
		KC_TAB,	 XXXXXXX, XXXXXXX, XXXXXXX,	XXXXXXX, KC_ENT,				SE_TILD, SE_UNDS, SE_PIPE,	KC_NUHS,	SE_ACUT, SE_CIRC,
		SE_CIRC, SE_ASTR, SE_AMPR, _______, _______, _______,			    SE_HASH, SE_EXLM, SE_QUES,	SE_DQUO,	SE_DLR,	  XXXXXXX,
				 _______, _______, _______,	_______, _______,				SE_PERC, SE_UNDS,  KC_NUBS, SE_GRV,  KC_SLSH,
								   _______,	_______, _______,		        _______,  _______,  _______
	),
//Code
	[4] = LAYOUT_split_3x6_3(
		_______, SE_DQUO, SE_COLN, SE_LBRC, SE_RBRC, SE_AT, 				_______,    _______,    SE_SLSH,    SE_BSLS,    _______,    _______,
		_______, SE_LCBR, SE_RCBR, SE_LPRN, SE_RPRN, SE_SCLN,				_______,    XXXXXXX,    _______,    _______,    _______,    _______,
				 SE_PERC, SE_HASH, SE_LABK, SE_RABK, SE_EQL,				_______,    _______,    _______,    _______,    _______,
								   _______,  _______, _______,		        _______,    _______,    _______
	),
// F-layer
	[5] = LAYOUT_split_3x6_3(
		_______, _______, _______, _______, _______, _______, 				KC_J,	KC_F7,	KC_F8, KC_F9, KC_F10, KC_LBRC,
		_______, _______, _______, _______, _______, _______,				KC_M,	KC_F4,	KC_F5, KC_F6, KC_F11, KC_QUOT,
				 _______, _______, _______, _______, _______, 				KC_K,	KC_F1,	KC_F2, KC_F3, KC_F12,
								   _______, _______, _______,		        _______,  _______, _______
	),
//Numpad
	[6] = LAYOUT_split_3x6_3(
		_______, _______, _______, _______, _______, _______, 				KC_PPLS,  KC_7, KC_8, KC_9, KC_PAST, XXXXXXX,
		_______, _______, _______, _______, _______, _______,				KC_PMNS,  KC_4, KC_5, KC_6, KC_PSLS, XXXXXXX,
				 _______, _______, _______, _______, _______, 				KC_PEQL,  KC_1, KC_2, KC_3, SE_PERC,
								   _______,  _______, _______,		        KC_DOT,	  KC_0, KC_COMM
	),
//System
	[7] = LAYOUT_split_3x6_3(
		LSFT(KC_TAB),  KC_ESC,  _______,  _______, _______,LCTL(KC_C),					XXXXXXX, XXXXXXX, KC_F5,   KC_Y,	KC_SCLN, KC_LBRC,
		KC_LCTL, _______, _______, KC_S, KC_ENT, LCTL(KC_V),					XXXXXXX, KC_LGUI, KC_SYRQ, KC_L,	KC_ENT,	  KC_QUOT,
				_______, _______,	_______,_______,LCTL(KC_X),			        KC_K,	 KC_H,	  KC_COMM, KC_DOT,  KC_SLSH,
						   KC_LGUI, KC_LSFT, KC_LALT,		                KC_SPC,  XXXXXXX,  DF(0)
	),

    [9] = LAYOUT_split_3x6_3(
    //,-----------------------------------------------------.                    ,-----------------------------------------------------.
        DF(0), UG_TOGG, MS_BTN2, MS_UP, MS_BTN1, MS_WHLU,                     KC_VOLU, XXXXXXX, KC_MUTE, XXXXXXX, XXXXXXX, XXXXXXX,
    //|--------+--------+--------+--------+--------+--------|                    |--------+--------+--------+--------+--------+--------|
        DF(1), UG_VALU, MS_LEFT, MS_DOWN, MS_RGHT, MS_WHLD,                     KC_VOLD, KC_MPRV, KC_MPLY, KC_MNXT, XXXXXXX, XXXXXXX,
    //|--------+--------+--------+--------+--------+--------|                    |--------+--------+--------+--------+--------+--------|
                UG_VALD, UG_NEXT, _______, _______, XXXXXXX,                      XXXXXXX, XXXXXXX, KC_MSTP, XXXXXXX, XXXXXXX,
    //|--------+--------+--------+--------+--------+--------+--------|  |--------+--------+--------+--------+--------+--------+--------|
                                            KC_LGUI, _______,  KC_SPC,     KC_ENT, _______, KC_RALT
                                        //`--------------------------'  `--------------------------'
    )
};
