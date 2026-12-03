// openpipe_V26_Teensy: OHMI chanter with USB MIDI output for Teensy.
// Revision timestamp: 2026-12-01 17:50:00 AEST (Australia/Brisbane).
// Further developed by David Jacobs with ChatGPT, 28 November 2026.
//
// OpenPipe acknowledgements
// Designed & Developed by OpenPipe (www.openpipe.cc).
// MPR121 driver adapted from OpenPipe Labs (copyright 2017).
// Fingering generator adapted from Xulio Coira (copyright 2017).
// Upstream: https://github.com/openpipelabs/OpenPipeLibrary
// Adapted for ohmi_V26_Teensy, 2026-11-28. The reused code is GPL-3.0-or-later.
// See the original notices in Mpr121.h and fingerings.py and the LICENSE file.
//
// One-hand OHMI chanter: touch pads to MPR121
// Presets: OHMI Highland and legacy OH 4 C and OH 4 D.
// Touch pad              MPR121       Wire colour
// Thumb (rear)          -> E9         Blue
// Finger 1 (top front)  -> E4         Yellow
// Finger 2              -> E2         Orange
// Finger 3              -> E1         Red
// Finger 4 (bottom)     -> E5         Green
// E5 selects notes in OHMI Highland.
// E5 is the ON switch for the legacy OH 4 C and OH 4 D presets.
//
// Legacy standard chanter: touch pads to MPR121
// Presets: Gaita Galega, Gaita Asturiana, and Great Highland Bagpipe.
// Touch pad              MPR121       Wire colour
// Left thumb (rear)     -> E9         Grey
// Left finger 1         -> E10        White
// Left finger 2         -> E6         Violet
// Left finger 3         -> E7         Blue
// Right finger 1        -> E4         Yellow
// Right thumb (ON)      -> E5         Green
// Right finger 2        -> E2         Orange
// Right finger 3        -> E1         Red
// Right finger 4        -> E0         Brown
//
// MPR121 to Teensy, all presets (I2C address 0x5A)
// MPR121 pin             Teensy pin   Wire colour
// SDA                   -> 18 (A4)    Yellow
// SCL                   -> 19 (A5)    Blue
// 3.3 V power input     -> 3.3V       Red
// GND                   -> GND        Black
// IRQ                   -> Leave unconnected (the sketch polls over I2C).
// Leave A2 and A3 free with this wiring.
//
// Compatible boards: Teensy LC, 3.5, 3.6, 4.0 and 4.1.
// Select the exact board and USB Type MIDI in Arduino IDE.
// Dependencies: Teensy board package with USB Type set to MIDI.
// Wire and USB MIDI come with the board package.
/*
OHMI Highland (A tonic)

Pattern order: rear thumb, index, middle, ring, little finger
0 = open    1 = touched

Note          Pattern   MPR121 sensors touched
G4 (low G)    11111     E9 E4 E2 E1 E5
A4 (low A)    11110     E9 E4 E2 E1
A4 (low A)    01110     E4 E2 E1
B4            11100     E9 E4 E2
C5            11001     E9 E4 E5
D5            10001     E9 E5
D5            10100     E9 E2
D5            11010     E9 E4 E1
E5            01100     E4 E2
E5            00001     E5
E5            11011     E9 E4 E1 E5
F5            11000     E9 E4
F5            01000     E4
G5 (high G)   10000     E9
G5 (high G)   00100     E2
G5 (high G)   01001     E4 E5
G5 (high G)   01111     E4 E2 E1 E5
A5 (high A)   00010     E1

Advanced fingerings from Digital chanter finger mapping.pdf, in table order

Note          Pattern   MPR121 sensors touched
E5            00001     E5
G5 (high G)   00100     E2
F5            01000     E4
G5 (high G)   01001     E4 E5
A4 (low A)    01110     E4 E2 E1
G5 (high G)   01111     E4 E2 E1 E5
D5            10100     E9 E2
D5            11010     E9 E4 E1
E5            11011     E9 E4 E1 E5

All other patterns are silent.
*/

#include <Arduino.h>
// Shared OPENPIPEV26 files, relative to this sketch folder:
// MPR121 driver: ../libraries/OPENPIPEV26/src/Mpr121.cpp and Mpr121.h
// Fingering generator: ../libraries/OPENPIPEV26/fingerings.py
// Generated tables: ../libraries/OPENPIPEV26/src/Fingerings.h
#include <OPENPIPEV26.h>
#include <OpenPipeConfig.h>

#if !defined(MIDI_INTERFACE) && !defined(USB_MIDI) && !defined(USB_MIDI4) && \
    !defined(USB_MIDI16) && !defined(USB_MIDI_SERIAL) && !defined(USB_MIDI4_SERIAL) && \
    !defined(USB_MIDI16_SERIAL) && !defined(USB_MIDI_AUDIO_SERIAL) && \
    !defined(USB_MIDI16_AUDIO_SERIAL) && !defined(USB_EVERYTHING)
#error "Enable MIDI under Tools > USB Type."
#else

// The current wiring uses the Teensy's dedicated 3.3V and GND pins.
constexpr bool USE_LEGACY_GPIO_POWER = false;

constexpr uint8_t MIDI_CHANNEL = 1;
constexpr uint8_t MIDI_PROGRAM = 66;  // Tenor sax, zero-based MIDI program
constexpr uint8_t NO_NOTE = 0xFF;

// Fingering: add // to the active #define and remove // from your choice.
// Leave one active as the firmware default. The USB Configurator can override it.
// To edit custom fingerings, use ../libraries/OPENPIPEV26/fingerings.py.
#ifndef FINGERING
#define FINGERING FINGERING_GAITA_GALEGA               // Default. E5 = ON
//#define FINGERING FINGERING_GAITA_ASTURIANA            // E5 = ON
//#define FINGERING FINGERING_GREAT_HIGHLAND_BAGPIPE     // E5 = ON
//#define FINGERING FINGERING_OH_4_C            // E5 = ON, C tonic
//#define FINGERING FINGERING_OH_4_D          // E5 = ON, D tonic
//#define FINGERING FINGERING_OHMI_HIGHLAND                // E5 = note (finger 4), A tonic
//#define FINGERING FINGERING_SOPRANO_RECORDER_SINGLE_HOLES // E5 = ON; partial holes open
#endif

static_assert(FINGERING >= 0 && FINGERING < TOTAL_FINGERINGS,
              "Select a fingering listed in Fingerings.h.");
uint8_t activeFingering = FINGERING;

uint8_t soundingNote = NO_NOTE;

void setup() {
  if (USE_LEGACY_GPIO_POWER) {
    Mpr121.power(A2, A3);
  } else {
    delay(500);  // Give the MPR121 time to power up before configuration.
  }
  Mpr121.config();
#if defined(ARDUINO_TEENSYLC)
  OpenPipeConfig::begin(FINGERING, OpenPipeConfig::TEENSY_LC_MIDI);
#elif defined(ARDUINO_TEENSY35)
  OpenPipeConfig::begin(FINGERING, OpenPipeConfig::TEENSY_35_MIDI);
#elif defined(ARDUINO_TEENSY36)
  OpenPipeConfig::begin(FINGERING, OpenPipeConfig::TEENSY_36_MIDI);
#elif defined(ARDUINO_TEENSY41)
  OpenPipeConfig::begin(FINGERING, OpenPipeConfig::TEENSY_41_MIDI);
#elif defined(ARDUINO_TEENSY40)
  OpenPipeConfig::begin(FINGERING, OpenPipeConfig::TEENSY_MIDI);
#else
#error "Select Teensy LC, 3.5, 3.6, 4.0 or 4.1 under Tools > Board."
#endif
  activeFingering = OpenPipeConfig::current();
  Mpr121.setFingering(activeFingering);
  usbMIDI.sendProgramChange(MIDI_PROGRAM, MIDI_CHANNEL);
  usbMIDI.send_now();
}

void loop() {
  OpenPipeConfig::poll();
  if (activeFingering != OpenPipeConfig::current()) {
    activeFingering = OpenPipeConfig::current();
    Mpr121.setFingering(activeFingering);
  }
  Mpr121.readFingers();
  const uint8_t note = FINGERING_USES_ON_SENSOR[activeFingering] && !Mpr121.isON() ? NO_NOTE : Mpr121.note;
  if (note == soundingNote) {
    return;
  }

  if (soundingNote != NO_NOTE) {
    usbMIDI.sendNoteOff(soundingNote, 0, MIDI_CHANNEL);
  }
  if (note != NO_NOTE) {
    usbMIDI.sendNoteOn(note, 127, MIDI_CHANNEL);
  }
  // Send the old Note Off and new Note On together when both are queued.
  usbMIDI.send_now();
  soundingNote = note;
}

#endif
