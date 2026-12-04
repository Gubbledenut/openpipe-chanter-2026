// openpipe_V26_XIAO: OHMI USB MIDI chanter for Seeed Studio XIAO RP2040.
// Revision timestamp: 2026-12-01 17:50:00 AEST (Australia/Brisbane).
// Further developed by David Jacobs with ChatGPT, 28 November 2026.
//
// OpenPipe acknowledgements
// Designed & Developed by OpenPipe (www.openpipe.cc).
// MPR121 driver adapted from OpenPipe Labs (copyright 2017).
// Fingering generator adapted from Xulio Coira (copyright 2017).
// Upstream: https://github.com/openpipelabs/OpenPipeLibrary
// Adapted for ohmi_V26_XIAO, 2026-11-28. The reused code is GPL-3.0-or-later.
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
// MPR121 to XIAO RP2040 (I2C address 0x5A)
// SDA                   -> D4 (GPIO6)   Yellow
// SCL                   -> D5 (GPIO7)   Blue
// 3.3 V power input     -> 3V3          Red
// GND                   -> GND          Black
// IRQ                   -> Leave unconnected.
//
// Arduino-Pico board package: Seeed XIAO RP2040, USB Stack: Adafruit TinyUSB.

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

#if !defined(ARDUINO_SEEED_XIAO_RP2040)
#error "Select Seeed XIAO RP2040 under Tools > Board."
#elif !defined(USE_TINYUSB)
#error "Select Adafruit TinyUSB under Tools > USB Stack."
#else

#include <Adafruit_TinyUSB.h>
// Shared OPENPIPEV26 files, relative to this sketch folder:
// MPR121 driver: ../libraries/OPENPIPEV26/src/Mpr121.cpp and Mpr121.h
// Fingering generator: ../libraries/OPENPIPEV26/fingerings.py
// Generated tables: ../libraries/OPENPIPEV26/src/Fingerings.h
#include <OPENPIPEV26.h>
#include <OpenPipeConfig.h>

constexpr uint8_t MIDI_CHANNEL = 1;
constexpr uint8_t MIDI_PROGRAM = 66;  // Tenor sax, zero-based MIDI program
constexpr uint8_t NO_NOTE = 0xFF;

// Fingering: add // to the active #define and remove // from your choice.
// Leave one active as the firmware default. The USB Configurator can override it.
// To edit custom fingerings, use ../libraries/OPENPIPEV26/fingerings.py.
#ifndef FINGERING
//#define FINGERING FINGERING_GAITA_GALEGA               // E5 = ON
//#define FINGERING FINGERING_GAITA_ASTURIANA            // E5 = ON
//#define FINGERING FINGERING_GREAT_HIGHLAND_BAGPIPE     // E5 = ON
//#define FINGERING FINGERING_OH_4_C            // E5 = ON, C tonic
//#define FINGERING FINGERING_OH_4_D          // E5 = ON, D tonic
#define FINGERING FINGERING_OHMI_HIGHLAND                // Default. E5 = note (finger 4), A tonic
//#define FINGERING FINGERING_SOPRANO_RECORDER_SINGLE_HOLES // E5 = ON; partial holes open
#endif

static_assert(FINGERING >= 0 && FINGERING < TOTAL_FINGERINGS,
              "Select a fingering listed in Fingerings.h.");
uint8_t activeFingering = FINGERING;

Adafruit_USBD_MIDI usbMidi;
uint8_t soundingNote = NO_NOTE;
bool programSent = false;

bool sendMidi(uint8_t message, uint8_t data1, uint8_t data2) {
  // USB-MIDI event packet on cable 0. For these messages the CIN matches
  // the high nibble of the MIDI status byte.
  const uint8_t packet[] = {
    uint8_t(message >> 4), uint8_t(message | (MIDI_CHANNEL - 1)), data1, data2
  };
  return usbMidi.writePacket(packet);
}

void setup() {
  usbMidi.begin();
  delay(500);
  // Arduino-Pico's XIAO variant uses D4 and D5 for the default Wire bus.
  Mpr121.config();
  OpenPipeConfig::begin(FINGERING, OpenPipeConfig::XIAO_MIDI);
  activeFingering = OpenPipeConfig::current();
  Mpr121.setFingering(activeFingering);
}

void loop() {
  OpenPipeConfig::poll();
  if (activeFingering != OpenPipeConfig::current()) {
    activeFingering = OpenPipeConfig::current();
    Mpr121.setFingering(activeFingering);
  }
  if (!TinyUSBDevice.mounted()) {
    programSent = false;
    soundingNote = NO_NOTE;
    return;
  }

  if (!programSent) {
    programSent = sendMidi(0xC0, MIDI_PROGRAM, 0);
    if (!programSent) {
      return;
    }
  }

  Mpr121.readFingers();
  const uint8_t note = FINGERING_USES_ON_SENSOR[activeFingering] && !Mpr121.isON() ? NO_NOTE : Mpr121.note;
  if (note == soundingNote) {
    return;
  }

  if (soundingNote != NO_NOTE) {
    if (!sendMidi(0x80, soundingNote, 0)) {
      return;
    }
    soundingNote = NO_NOTE;
  }

  if (note != NO_NOTE && sendMidi(0x90, note, 127)) {
    soundingNote = note;
  }
}

#endif
