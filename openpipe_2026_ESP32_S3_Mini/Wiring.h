// BUTTON_COUNT in the .ino defaults to 0. Sequential wiring uses the first N of
// SW1 ELE9, SW2 ELE10, SW3 ELE11. Legacy wiring allows only 0 or 1.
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
 * GPIO10 and BOOT mirror SW1 during play. Keep onboard B for recovery.
 * Master and drone pots (10 kΩ linear) remain on GPIO1 and GPIO2.
 * Divided breath remains on GPIO3. DAC I2S and reset GPIO4-7. MPR121 GPIO8/9. DAC control GPIO11/12.
 *
 * 1. MPR121 electrodes (ELECTRODE_LAYOUT 1, default)
 * 4-hole Highland: E0=T1, E1-E4=fingers 1-4. Leave E5-E8 open.
 * 7-hole: E0=T1, E1-E7=holes 1-7, E8=T2. OHMI 7-hole uses E0-E4.
 * Only Single Hole Recorder uses T2 as the bell. Half thumb plays open.
 * Sequential electrodes, both finger layouts: SW1=E9, SW2=E10, SW3=E11. Normally open switches to GND.
 * Fit any subset. Internal pull-ups, no diode. Do not connect a voltage.
 * Original wiring: set ELECTRODE_LAYOUT 0 and SEPARATE_DAC_I2C 0.
 * Legacy 4-hole T1,1-4: E9 E4 E2 E1 E5.
 * Legacy 7-hole T1,1-7,T2: E9 E10 E6 E7 E4 E2 E1 E0 E5.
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
 * VIN -> USB 5V, GND -> GND. DAC address 0x18.
 * SEPARATE_DAC_I2C 1: SDA=GPIO11, SCL=GPIO12. Set 0 for shared GPIO8/9.
 * BCK -> GPIO4, WSEL -> GPIO5, DIN -> GPIO6, RST -> GPIO7. Leave MCK open.
 * Two B10K pots: outer lugs to 3V3 and GND. Never use 5V for the pots.
 * Master wiper -> GPIO1, drone wiper -> GPIO2.
 * With no pots set USE_VOLUME_POTS 0 and leave GPIO1 and GPIO2 open.
 * Assign DAC up/down in Configurator to replace either pot independently.
 */
