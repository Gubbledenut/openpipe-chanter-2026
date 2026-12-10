// OpenPipe 2026 ESP32 S3 Mini for Waveshare ESP32-S3-Zero (WS-25081).
// Firmware version: 26.3.7
// Revision timestamp: 2026-12-10 (Australia/Brisbane)
// Developed by David Jacobs with ChatGPT, 7 December 2026.
// Uses OpenPipe fingering tables. See LICENSE.
//
// Touch pads connect to an MPR121 at I2C address 0x5A, using the same
// electrode assignments and fingering driver as the Teensy and XIAO sketches.
// The board sends MIDI over USB and Bluetooth Low Energy; it has no local audio.

#include <Arduino.h>
#if !defined(ARDUINO_WAVESHARE_ESP32_S3_ZERO) || ARDUINO_USB_MODE != 0
#error "Select Waveshare ESP32-S3-Zero and USB-OTG (TinyUSB)."
#endif

#include <USB.h>
#include <USBMIDI.h>
#include <USBCDC.h>
#include <tusb.h>
#include <Wire.h>
#include <OPENPIPE2026.h>
#include <OpenPipeConfig.h>
#include "BleMidi.h"

// Fingering: comment out the active #define and uncomment your choice.
// Keep one active as the startup default. The USB Configurator can override it.
// Edit custom fingerings in ../libraries/OPENPIPE2026/fingerings.py.
#ifndef FINGERING
//#define FINGERING FINGERING_OHMI_HIGHLAND                        // Original five-pad layout; E5 is finger 4.
//#define FINGERING FINGERING_OHMI_HIGHLAND_7_HOLE                 // T1 + holes 1–4; E5 unused.
//#define FINGERING FINGERING_GREAT_HIGHLAND_BAGPIPE              // T2 = ON
//#define FINGERING FINGERING_UILLEANN_PIPES                     // T2 = ON
#define FINGERING FINGERING_GAITA_GALEGA                       // Default. T2 = ON
//#define FINGERING FINGERING_GAITA_ASTURIANA                    // T2 = ON
//#define FINGERING FINGERING_SACKPIPA                           // T2 = ON
//#define FINGERING FINGERING_LOW_G_CHANTER_SEVEN_FINGER_TONIC   // T2 = ON
//#define FINGERING FINGERING_NORTHUMBRIAN_SMALLPIPES_HIGH_G      // T2 = ON
//#define FINGERING FINGERING_MUSETTE_DE_COUR_SIX_FINGER_TONIC    // T2 = ON
//#define FINGERING FINGERING_CORNEMUSE_DU_CENTRE_16_POUCES       // T2 selects notes
//#define FINGERING FINGERING_GRANDE_CORNEMUSE_20_POUCES         // T2 selects notes
//#define FINGERING FINGERING_SOPRANO_RECORDER_SINGLE_HOLES      // T2 = ON
//#define FINGERING FINGERING_OH_4_C                             // Legacy; T2 = ON
//#define FINGERING FINGERING_OH_4_D                             // Legacy; T2 = ON
#endif

constexpr char USB_MIDI_NAME[] = "OpenPipe2026";
USBMIDI usbMidi(USB_MIDI_NAME);
#if !ARDUINO_USB_CDC_ON_BOOT
USBCDC usbSerial;
#endif
constexpr uint8_t NO_NOTE = 0xFF;
constexpr uint8_t MIDI_PROGRAM = 66;
constexpr uint32_t TOUCH_POLL_US = 1000;
constexpr uint8_t MPR121_SDA_PIN = 8;
constexpr uint8_t MPR121_SCL_PIN = 9;
static_assert(FINGERING < TOTAL_FINGERINGS, "Select a fingering from Fingerings.h.");

uint8_t activeFingering = FINGERING;
uint8_t soundingNote = NO_NOTE;
bool programSent = false;
uint8_t bleSoundingNote = NO_NOTE;
bool bleProgramSent = false;
uint32_t lastPoll = 0;

bool sendMidi(uint8_t status, uint8_t first, uint8_t second) {
  midiEventPacket_t packet{uint8_t(status >> 4), status, first, second};
  return usbMidi.writePacket(&packet);
}

void serviceUsbMidi(uint8_t note) {
  if (!tud_mounted()) {
    programSent = false;
    soundingNote = NO_NOTE;
    return;
  }
  if (!programSent) {
    programSent = sendMidi(0xC0, MIDI_PROGRAM, 0);
    if (!programSent) return;
  }
  if (note == soundingNote) return;
  if (soundingNote != NO_NOTE) {
    if (!sendMidi(0x80, soundingNote, 0)) return;
    soundingNote = NO_NOTE;
  }
  if (note != NO_NOTE && sendMidi(0x90, note, 127)) soundingNote = note;
}

void serviceBleMidi(uint8_t note) {
  if (!bleMidiReady() || !bleMidiSubscribed()) {
    bleProgramSent = false;
    bleSoundingNote = NO_NOTE;
    return;
  }
  if (!bleProgramSent) {
    if (!sendBleMidi(0xC0, MIDI_PROGRAM, 0)) return;
    bleProgramSent = true;
  }
  if (note == bleSoundingNote) return;
  if (bleSoundingNote != NO_NOTE) {
    if (!sendBleMidi(0x80, bleSoundingNote, 0)) return;
    bleSoundingNote = NO_NOTE;
  }
  if (note != NO_NOTE && sendBleMidi(0x90, note, 127)) bleSoundingNote = note;
}

void serviceBleConfigurator() {
  uint8_t request[OpenPipeConfig::MAX_FRAME];
  size_t requestLength = 0;
  if (!readBleMidiSysEx(request, sizeof(request), requestLength)) return;

  uint8_t response[OpenPipeConfig::MAX_FRAME];
  size_t responseLength = 0;
  if (OpenPipeConfig::processBleSysEx(request, requestLength, response,
                                      sizeof(response), responseLength)) {
    sendBleMidiSysEx(response, responseLength);
  }
}

void setup() {
  USB.productName(USB_MIDI_NAME);
  usbMidi.begin();
#if !ARDUINO_USB_CDC_ON_BOOT
  usbSerial.begin(115200);
#endif
  USB.begin();
  Wire.setPins(MPR121_SDA_PIN, MPR121_SCL_PIN);
  Mpr121.config();
  OpenPipeConfig::begin(FINGERING, OpenPipeConfig::ESP32S3_MIDI);
  activeFingering = OpenPipeConfig::current();
  Mpr121.setFingering(activeFingering);
  startBleMidi();
}

void loop() {
  static uint8_t note = NO_NOTE;
  OpenPipeConfig::poll();
  serviceBleConfigurator();

  const uint8_t preset = OpenPipeConfig::current();
  if (preset != activeFingering) {
    activeFingering = preset;
    Mpr121.setFingering(activeFingering);
  }

  const uint32_t now = micros();
  if (now - lastPoll >= TOUCH_POLL_US) {
    lastPoll = now;
    const uint16_t touch = Mpr121.readFingers();
    OpenPipeConfig::setTouchMask(touch);
    const bool useOn = FINGERING_USES_ON_SENSOR[activeFingering];
    const bool on = Mpr121.isON();
    note = useOn && !on ? NO_NOTE : Mpr121.note;
  }

  serviceUsbMidi(note);
  serviceBleMidi(note);
}
