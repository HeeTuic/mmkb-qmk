/* SPDX-License-Identifier: GPL-2.0-or-later */

#include QMK_KEYBOARD_H

enum charybdis_keymap_layers {
    LAYER_BASE = 0,
    LAYER_LOWER,
    LAYER_RAISE,
};

#define LOWER MO(LAYER_LOWER)
#define RAISE MO(LAYER_RAISE)

/*
 * Key order follows the physical order of the board:
 *   rows 0-3   left hand (6 keys), right hand (6 keys)
 *   thumb row  left 3 keys, right 2 keys
 *   thumb row  left 2 keys, right 1 key
 *
 * Layer 1 and 2 are reached with the LOWER and RAISE thumb keys.
 */
// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

    [LAYER_BASE] = LAYOUT(
        KC_ESC,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,
        KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_MINS,
        KC_TAB,  KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,
        KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_BSLS,
        KC_LSFT, KC_A,    KC_S,    KC_D,    KC_F,    KC_G,
        KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN, KC_QUOT,
        KC_LCTL, KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,
        KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH, KC_LALT,
        KC_LGUI, KC_SPC,  LOWER,   RAISE,   KC_ENT,
        KC_LALT, KC_BSPC, KC_DEL),

    [LAYER_LOWER] = LAYOUT(
        KC_TILD, KC_EXLM, KC_AT,   KC_HASH, KC_DLR,  KC_PERC,
        KC_CIRC, KC_AMPR, KC_ASTR, KC_LPRN, KC_RPRN, KC_UNDS,
        RM_NEXT, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
        KC_LBRC, KC_P7,   KC_P8,   KC_P9,   KC_RBRC, XXXXXXX,
        RM_TOGG, KC_LGUI, KC_LALT, KC_LCTL, KC_LSFT, XXXXXXX,
        KC_PPLS, KC_P4,   KC_P5,   KC_P6,   KC_PMNS, KC_PEQL,
        RM_PREV, XXXXXXX, XXXXXXX, XXXXXXX, EE_CLR,  QK_BOOT,
        KC_PAST, KC_P1,   KC_P2,   KC_P3,   KC_PSLS, KC_PDOT,
        XXXXXXX, XXXXXXX, _______, XXXXXXX, _______,
        XXXXXXX, XXXXXXX, KC_P0),

    [LAYER_RAISE] = LAYOUT(
        KC_F12,  KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,
        KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,
        KC_MNXT, XXXXXXX, XXXXXXX, XXXXXXX, SNIPING, SNP_TOG,
        DRG_TOG, DRGSCRL, XXXXXXX, XXXXXXX, XXXXXXX, KC_VOLU,
        KC_MPLY, KC_LEFT, KC_UP,   KC_DOWN, KC_RGHT, S_D_RMOD,
        S_D_MOD, KC_RSFT, KC_RCTL, KC_RALT, KC_RGUI, KC_MUTE,
        KC_MPRV, KC_HOME, KC_PGUP, KC_PGDN, KC_END,  DPI_RMOD,
        DPI_MOD, EE_CLR,  XXXXXXX, XXXXXXX, XXXXXXX, KC_VOLD,
        _______, _______, XXXXXXX, _______, XXXXXXX,
        _______, _______, XXXXXXX),
};
// clang-format on

/*
 * Rotary encoder: one entry per layer, in the order
 * { counter-clockwise, clockwise }.
 *
 * The base layer scrolls the mouse wheel, which needs MOUSEKEY_ENABLE; it is
 * enabled through the "mousekey" feature in keyboard.json.
 */
#ifdef ENCODER_MAP_ENABLE
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [LAYER_BASE]  = { ENCODER_CCW_CW(MS_WHLU, MS_WHLD) },
    [LAYER_LOWER] = { ENCODER_CCW_CW(KC_PGDN, KC_PGUP) },
    [LAYER_RAISE] = { ENCODER_CCW_CW(DPI_RMOD, DPI_MOD) },
};
#endif
