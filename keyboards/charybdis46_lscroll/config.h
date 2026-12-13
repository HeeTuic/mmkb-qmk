/*
 * Copyright 2021 Quentin LEBASTARD <qlebastard@gmail.com>
 * Copyright 2021 Charly Delay <charly@codesink.dev> (@0xcharly)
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

#pragma once

/* -------------------------------------------------------------------------- */
/* Controller                                                                 */
/* -------------------------------------------------------------------------- */

/*
 * Pro Micro compatible controller with an RP2040.
 * The pins below follow the pinout used by the BastardKB 4x6 boards.
 */

/* Handedness.
 *
 * Both halves are flashed with this same firmware. The active side is selected
 * by the 5.1k resistor fitted on the controller's SPLIT_HAND pad (GP15), so
 * either half can be the USB master. The polarity below matches the resistor
 * layout of this board.
 */
#define SPLIT_HAND_PIN GP15
#define SPLIT_HAND_PIN_LOW_IS_LEFT

/* -------------------------------------------------------------------------- */
/* Trackball                                                                  */
/* -------------------------------------------------------------------------- */

/* The sensor sits on the right half. */
#define SPLIT_POINTING_ENABLE
#define POINTING_DEVICE_RIGHT

/* Limit how often the sensor is polled. */
#define POINTING_DEVICE_TASK_THROTTLE_MS 1

/* Invert the X axis of mouse reports. */
#define POINTING_DEVICE_INVERT_X

/* SPI bus shared with the sensor. */
#define SPI_DRIVER SPID0
#define SPI_SCK_PIN GP22
#define SPI_MISO_PIN GP20
#define SPI_MOSI_PIN GP23
#define POINTING_DEVICE_CS_PIN GP16

/* Trackball rotation, in degrees. */
#define ROTATIONAL_TRANSFORM_ANGLE -25

/* -------------------------------------------------------------------------- */
/* Rotary encoder                                                             */
/* -------------------------------------------------------------------------- */

/*
 * One EC11 on the left half, wired to the trackball header of that half:
 *
 *   A -> GP22   (SCK pad)
 *   B -> GP20   (MISO pad)
 *   C -> GND
 *
 * The right half keeps GP22/GP20 for the trackball SPI bus; only the left half
 * runs the encoder code, so the two uses do not overlap.
 *
 * The keycodes produced by each rotation direction are defined per layer in
 * keymaps/vial/keymap.c and can also be changed live from Vial.
 */
#define ENCODER_A_PINS \
    { GP22 }
#define ENCODER_B_PINS \
    { GP20 }

/* One step per detent, which matches a standard EC11. */
#define ENCODER_RESOLUTION 4

/* -------------------------------------------------------------------------- */
/* Reset                                                                      */
/* -------------------------------------------------------------------------- */

#define RP2040_BOOTLOADER_DOUBLE_TAP_RESET
#define RP2040_BOOTLOADER_DOUBLE_TAP_RESET_LED GP17
#define RP2040_BOOTLOADER_DOUBLE_TAP_RESET_TIMEOUT 1000U
