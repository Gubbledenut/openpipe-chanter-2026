#pragma once
/*
 * openpipe_2026_ESP32_S3_Mini | Wiring reference only
 * Edit hardware and fingering options in openpipe_2026_ESP32_S3_Mini.ino.
 * Power off before wiring. Use common ground and 3.3 V logic.
 *
 * OPTIONAL FUNCTION / UPLOAD: GPIO10 -- normally open momentary -- GND.
 * USB-C down, components facing you: 4th pad down left (10), 2nd up right (GND).
 * USE_GPIO10_SWITCH 1 enables the internal pull-up. No diode needed.
 * After initial installation, hold while connecting USB and release after 2 s.
 * Both buttons share gestures during play. Keep onboard B for recovery.
 * Master and drone pots (10 kΩ linear) remain on GPIO1 and GPIO2.
 * Divided breath remains on GPIO3. DAC GPIO4-7 and I2C GPIO8/9 unchanged.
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
 * MPR121 to Waveshare ESP32-S3-Zero (I2C address 0x5A)
 * SDA -> GPIO8, SCL -> GPIO9, power -> 3V3, GND -> GND. Leave IRQ open.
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
 *   OUT ---- 10 kOhm ----+---- GPIO3
 *                        |
 *                     15 kOhm
 *                        |
 *                       GND
 *
 * Check the junction voltage before connecting the ADC.
 * XGZP6847A 0.30-2.70 V nominal, MPX5010GP 0.12-2.82 V nominal.
 * GPIO3 is a strapping pin. Verify startup with the divider attached.
 *
 * 3. OPTIONAL LOCAL AUDIO AND LEVEL CONTROLS
 * Optional TLV320DAC3100 breakout, headphone jack output
 * VIN -> USB 5V, GND -> GND. Share SDA (GPIO8) and SCL (GPIO9) with MPR121.
 * BCK -> GPIO4, WSEL -> GPIO5, DIN -> GPIO6, RST -> GPIO7. Leave MCK open.
 * Two B10K pots: outer lugs to 3V3 and GND. Never use 5V for the pots.
 * Master wiper -> GPIO1, drone wiper -> GPIO2.
 * With DAC and no pots, tie GPIO1 to 3V3 and GPIO2 to GND.
 */
