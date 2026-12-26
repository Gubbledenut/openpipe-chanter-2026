#pragma once
/*
 * pico2w_openpipe_wifi | Wiring reference only
 * Edit hardware and fingering options in pico2w_openpipe_wifi.ino.
 * Power off before wiring. Use common ground and 3.3 V logic.
 *
 * 1. TOUCH ELECTRODES AND MPR121
 * One-hand OHMI chanter: touch pads to MPR121
 * Presets: OHMI Highland and legacy OH 4 C and OH 4 D.
 * Touch pad              MPR121       Wire colour
 * Thumb (rear)          -> E9         Blue
 * Finger 1 (top front)  -> E4         Yellow
 * Finger 2              -> E2         Orange
 * Finger 3              -> E1         Red
 * Finger 4 (bottom)     -> E5         Green
 * E5 selects notes in OHMI Highland.
 * OHMI Highland (7-hole): T1 and holes 1-4 use E9, E10, E6, E7, E4.
 * E5 is the ON switch for the legacy OH 4 C and OH 4 D presets.
 *
 * Legacy standard chanter: touch pads to MPR121
 * Presets: Gaita Galega, Gaita Asturiana, and Great Highland Bagpipe.
 * Touch pad              MPR121       Wire colour
 * Left thumb (rear)     -> E9         Grey
 * Left finger 1         -> E10        White
 * Left finger 2         -> E6         Violet
 * Left finger 3         -> E7         Blue
 * Right finger 1        -> E4         Yellow
 * Right thumb (ON)      -> E5         Green
 * Right finger 2        -> E2         Orange
 * Right finger 3        -> E1         Red
 * Right finger 4        -> E0         Brown
 *
 * MPR121 to Pico 2 W (I2C address 0x5A)
 * SDA                   -> GP4 (pin 6)   Yellow
 * SCL                   -> GP5 (pin 7)   Blue
 * 3.3 V power input     -> 3V3 OUT (pin 36)
 * GND                   -> GND (pin 38)
 * IRQ                   -> Leave unconnected.
 *
 * 2. OPTIONAL BREATH SENSOR
 * Select one 5 V sensor. Check the pin 1 marking before connecting power.
 * PRESSURE_SENSOR 2   XGZP6847A module, 0-5 kPa
 *   Pin 1 open, 2 and 4 +5 V, 3 and 6 GND, 5 OUT.
 * PRESSURE_SENSOR 1   MPX5010GP
 *   Pin 1 OUT, 2 GND, 3 +5 V.
 *
 * Use one divider for either sensor. Never connect OUT directly to the ADC.
 *
 *   OUT ---- 10 kOhm ----+---- GP26 (ADC0, pin 31)
 *                        |
 *                     15 kOhm
 *                        |
 *                       GND
 *
 * Check the junction voltage before connecting the ADC.
 * XGZP6847A 0.30-2.70 V nominal, MPX5010GP 0.12-2.82 V nominal.
 * Use VBUS (pin 40) for 5 V when USB powered, AGND (pin 33) for the
 * divider and common ground. Check sensor package numbering before wiring.
 * No DAC, audio pots or display. Audio plays on the connected device.
 */
