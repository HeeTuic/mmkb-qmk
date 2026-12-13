/* SPDX-License-Identifier: GPL-2.0-or-later */

#pragma once

#ifdef VIA_ENABLE
/* Ten dynamic layers are exposed in Vial (layers 0-9). */
#    define DYNAMIC_KEYMAP_LAYER_COUNT 10

#    ifdef VIAL_ENABLE
/* Unique identifier for this keyboard. Do not reuse it on another board. */
#        define VIAL_KEYBOARD_UID \
            { 0x43, 0x68, 0x61, 0x34, 0x78, 0x36, 0x57, 0x01 }
#        define VIAL_UNLOCK_COMBO_ROWS \
            { 0, 5 }
#        define VIAL_UNLOCK_COMBO_COLS \
            { 0, 0 }

#        define VIAL_TAP_DANCE_ENTRIES 32
#        define VIAL_COMBO_ENTRIES 32
#        define VIAL_KEY_OVERRIDE_ENTRIES 32
#        define DYNAMIC_KEYMAP_MACRO_COUNT 32
#    endif /* VIAL_ENABLE */
#endif     /* VIA_ENABLE */

#define SPLIT_WATCHDOG_ENABLE
#define SPLIT_WATCHDOG_TIMEOUT 3000

#define NO_ACTION_ONESHOT

#ifndef TAPPING_TERM
#    define TAPPING_TERM 200
#endif

#define TAPPING_FORCE_HOLD
#define PERMISSIVE_HOLD
