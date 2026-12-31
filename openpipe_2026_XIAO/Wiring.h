// BUTTON_COUNT in the .ino defaults to 0. Sequential wiring uses the first N of
// SW1 ELE9, SW2 ELE10, SW3 ELE11. Legacy wiring allows only 0 or 1.
#pragma once
/*
 * openpipe_2026_XIAO | Wiring reference only
 * D10 is DAC reset in split mode. Remove any switch from D10 before upload.
 * Edit hardware and fingering options in openpipe_2026_XIAO.ino.
 * Power off before wiring. Use common ground and 3.3 V logic.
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
 * Leave D0 and D1 disconnected.
 *
 * 3. OPTIONAL LOCAL AUDIO AND LEVEL CONTROLS
 * TLV320DAC3100 breakout: VIN=XIAO 5V (USB VBUS), GND=common GND.
 * SEPARATE_DAC_I2C 1: DAC SDA=D9 (GPIO4), SCL=D3 (GPIO29), RST=D10 (GPIO3).
 * SEPARATE_DAC_I2C 0: DAC SDA=D4, SCL=D5, RST=D9 (original wiring).
 * For legacy electrodes use SW1 on ELE11 with split DAC or D10 otherwise.
 * Power the MPR121 from 3V3. All signals use 3.3 V logic.
 * BCK=D6 WSEL=D7 DIN=D8. Use the DAC's 3.5 mm jack.
 * SW1 (E9) drone toggle. SW2 (E10) master. SW3 (E11) drone level.
 * Single press down 5%, double press up 5% on SW2/SW3. All programmable.
 * Each switch to GND, normally open. Leave D0 and D1 disconnected.
 *
 * 4. ELECTRODE PATTERNS FOR TESTING
 * 4-hole Highland (A tonic)
 *
 * Pattern order: rear thumb, index, middle, ring, little finger
 * 0 = open    1 = touched
 *
 * Note          Pattern   MPR121 sensors touched
 * G4 (low G)    11111     E0 E1 E2 E3 E4
 * A4 (low A)    11110     E0 E1 E2 E3
 * A4 (low A)    01110     E1 E2 E3
 * B4            11100     E0 E1 E2
 * C5            11001     E0 E1 E4
 * D5            10001     E0 E4
 * D5            10100     E0 E2
 * D5            11010     E0 E1 E3
 * E5            01100     E1 E2
 * E5            00001     E4
 * E5            11011     E0 E1 E3 E4
 * F5            11000     E0 E1
 * F5            01000     E1
 * G5 (high G)   10000     E0
 * G5 (high G)   00100     E2
 * G5 (high G)   01001     E1 E4
 * G5 (high G)   01111     E1 E2 E3 E4
 * A5 (high A)   00010     E3
 *
 * Advanced fingerings from Digital chanter finger mapping.pdf, in table order
 *
 * Note          Pattern   MPR121 sensors touched
 * E5            00001     E4
 * G5 (high G)   00100     E2
 * F5            01000     E1
 * G5 (high G)   01001     E1 E4
 * A4 (low A)    01110     E1 E2 E3
 * G5 (high G)   01111     E1 E2 E3 E4
 * D5            10100     E0 E2
 * D5            11010     E0 E1 E3
 * E5            11011     E0 E1 E3 E4
 *
 * All other patterns are silent.
 */
