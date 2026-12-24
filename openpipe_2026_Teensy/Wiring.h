#pragma once
/*
 * openpipe_2026_Teensy | Wiring reference only
 * Edit hardware and fingering options in openpipe_2026_Teensy.ino.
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
 * MPR121 to Teensy, all presets (I2C address 0x5A)
 * MPR121 pin             Teensy pin   Wire colour
 * SDA                   -> 18 (A4)    Yellow
 * SCL                   -> 19 (A5)    Blue
 * 3.3 V power input     -> 3.3V       Red
 * GND                   -> GND        Black
 * IRQ                   -> Leave unconnected (the sketch polls over I2C).
 * A2 (pin 16) is reserved for the optional breath sensor; A3 remains free.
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
 *   OUT ---- 10 kOhm ----+---- A2 (pin 16)
 *                        |
 *                     15 kOhm
 *                        |
 *                       GND
 *
 * Check the junction voltage before connecting the ADC.
 * XGZP6847A 0.30-2.70 V nominal, MPX5010GP 0.12-2.82 V nominal.
 * Keep USE_LEGACY_GPIO_POWER false when using A2 for breath.
 *
 * 3. OPTIONAL LOCAL AUDIO AND LEVEL CONTROLS
 * Headphone output: Teensy Audio Adapter Rev D or D2, using its 3.5 mm jack.
 * For wired mounting: 7 -> DIN, 20 -> LRCLK, 21 -> BCLK, 23 -> MCLK,
 * 18 -> SDA, 19 -> SCL, plus 3.3 V and GND. SDA/SCL are shared with the MPR121.
 * Keep the headphone jack sleeve isolated from Teensy GND.
 *
 * Optional local-audio pots: two B10K (10 kOhm linear) potentiometers.
 * Pot                 Outer terminal 1    Center wiper       Outer terminal 3
 * Master volume       Teensy 3.3 V        A0 (pin 14)        Teensy GND
 * Drone level      Teensy 3.3 V        A1 (pin 15)        Teensy GND
 * Use Teensy GND for both pots. Swap the two outer wires if a knob turns backwards.
 * Master sets headphone level. A1 sets drone level.
 * With the audio board and no pots, tie A0 to 3.3 V and A1 to GND.
 *
 * 4. ELECTRODE PATTERNS FOR TESTING
 * OHMI Highland (A tonic)
 *
 * Pattern order: rear thumb, index, middle, ring, little finger
 * 0 = open    1 = touched
 *
 * Note          Pattern   MPR121 sensors touched
 * G4 (low G)    11111     E9 E4 E2 E1 E5
 * A4 (low A)    11110     E9 E4 E2 E1
 * A4 (low A)    01110     E4 E2 E1
 * B4            11100     E9 E4 E2
 * C5            11001     E9 E4 E5
 * D5            10001     E9 E5
 * D5            10100     E9 E2
 * D5            11010     E9 E4 E1
 * E5            01100     E4 E2
 * E5            00001     E5
 * E5            11011     E9 E4 E1 E5
 * F5            11000     E9 E4
 * F5            01000     E4
 * G5 (high G)   10000     E9
 * G5 (high G)   00100     E2
 * G5 (high G)   01001     E4 E5
 * G5 (high G)   01111     E4 E2 E1 E5
 * A5 (high A)   00010     E1
 *
 * Advanced fingerings from Digital chanter finger mapping.pdf, in table order
 *
 * Note          Pattern   MPR121 sensors touched
 * E5            00001     E5
 * G5 (high G)   00100     E2
 * F5            01000     E4
 * G5 (high G)   01001     E4 E5
 * A4 (low A)    01110     E4 E2 E1
 * G5 (high G)   01111     E4 E2 E1 E5
 * D5            10100     E9 E2
 * D5            11010     E9 E4 E1
 * E5            11011     E9 E4 E1 E5
 *
 * All other patterns are silent.
 */
