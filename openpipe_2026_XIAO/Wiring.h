#pragma once
/*
 * openpipe_2026_XIAO | Wiring reference only
 * Optional normally open momentary switch between D10 (GPIO3) and GND. The internal pull-up needs no external resistor. Tap to toggle the drone, double-tap for the next bank or hold for 2 seconds for MIDI panic. Assign gestures in Configurator 26.2.63 or Local Configurator 1.4.1-L. A switch held at startup must be released before use. Uploading is unchanged.
 * Edit hardware and fingering options in openpipe_2026_XIAO.ino.
 * Power off before wiring. Use common ground and 3.3 V logic.
 *
 * 1. TOUCH ELECTRODES AND MPR121
 * 4-hole chanter: touch pads to MPR121
 * Presets: 4-hole Highland and legacy OH 4 C and OH 4 D.
 * Touch pad              MPR121       Wire colour
 * Thumb (rear)          -> E9         Blue
 * Finger 1 (top front)  -> E4         Yellow
 * Finger 2              -> E2         Orange
 * Finger 3              -> E1         Red
 * Finger 4 (bottom)     -> E5         Green
 * E5 selects notes in 4-hole Highland.
 * OHMI Highland (7-hole): T1 and holes 1-4 use E9, E10, E6, E7, E4.
 * E5 is the ON switch for the legacy OH 4 C and OH 4 D presets.
 *
 * 7-hole chanter: touch pads to MPR121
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
 * MPR121 to XIAO RP2040 (I2C address 0x5A)
 * SDA                   -> D4 (GPIO6)   Yellow
 * SCL                   -> D5 (GPIO7)   Blue
 * 3.3 V power input     -> 3V3          Red
 * GND                   -> GND          Black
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
 *   OUT ---- 10 kOhm ----+---- D2 (GPIO28 / ADC2)
 *                        |
 *                     15 kOhm
 *                        |
 *                       GND
 *
 * Check the junction voltage before connecting the ADC.
 * XGZP6847A 0.30-2.70 V nominal, MPX5010GP 0.12-2.82 V nominal.
 * Reserve D0 and D1 for audio controls.
 *
 * 3. OPTIONAL LOCAL AUDIO AND LEVEL CONTROLS
 * TLV320DAC3100 breakout: VIN=XIAO 5V (USB VBUS), GND=common GND.
 * XIAO D4 (SDA) goes to both DAC SDA and MPR121 SDA.
 * XIAO D5 (SCL) goes to both DAC SCL and MPR121 SCL.
 * Power the MPR121 and pot outer lugs from 3V3. All signals use 3.3 V logic.
 * BCK=D6 WSEL=D7 DIN=D8 RST=D9. Use the DAC's 3.5 mm jack.
 * Optional local-audio pots (two B10K): outer lugs to 3V3 and GND. D1 sets drone level.
 * With the audio board and no pots, tie D0 to 3V3 and D1 to GND.
 * Master wiper to D0, drone level wiper to D1. See XIAO-Audio-Pinout.svg.
 *
 * 4. ELECTRODE PATTERNS FOR TESTING
 * 4-hole Highland (A tonic)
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
