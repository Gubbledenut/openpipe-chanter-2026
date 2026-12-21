// OpenPipe 26.3.15 USB and Bluetooth MIDI for XIAO nRF52840 Plus.
// Original OpenPipe by Xulio Coira / OpenPipe Labs; see bundled LICENSE.
// MIDI-only: no DAC, sample playback, or onboard audio.
#include <Arduino.h>

#if !defined(ARDUINO_Seeed_XIAO_nRF52840_Plus)
#error "Select Seeed XIAO nRF52840 Plus under Tools > Board."
#endif

#include <Adafruit_TinyUSB.h>
#include <Wire.h>
#include <OPENPIPE2026.h>
#include <OpenPipeConfig.h>
#include "BleMidi.h"

constexpr uint8_t NO_NOTE = 0xFF;
constexpr uint8_t MIDI_PROGRAM = 66;
#ifndef FINGERING
#define FINGERING FINGERING_GAITA_GALEGA
#endif
static_assert(FINGERING < TOTAL_FINGERINGS, "Select a fingering from Fingerings.h");

Adafruit_USBD_MIDI usbMidi;
uint8_t currentFingering = FINGERING;
uint8_t usbNote = NO_NOTE, bleNote = NO_NOTE;
bool usbProgramSent = false, bleProgramSent = false, bleNotesCleared = false;
uint32_t lastTouchPoll = 0, lastBleGeneration = 0;
uint8_t bleResponse[OpenPipeConfig::MAX_FRAME];
size_t bleResponseLength = 0;

bool sendUsb(uint8_t status, uint8_t first, uint8_t second) {
  const uint8_t packet[] = {uint8_t(status >> 4), status, first, second};
  return usbMidi.writePacket(packet);
}

void serviceUsb(uint8_t note) {
  if (!TinyUSBDevice.mounted()) {
    usbProgramSent = false;
    usbNote = NO_NOTE;
    return;
  }
  if (!usbProgramSent) {
    if (!sendUsb(0xC0, MIDI_PROGRAM, 0)) return;
    usbProgramSent = true;
  }
  if (note == usbNote) return;
  if (usbNote != NO_NOTE) {
    if (!sendUsb(0x80, usbNote, 0)) return;
    usbNote = NO_NOTE;
  }
  if (note != NO_NOTE && sendUsb(0x90, note, 127)) usbNote = note;
}

void serviceBle(uint8_t note) {
  reportBleMidiErrors();
  const uint32_t generation = bleMidiGeneration();
  if (generation != lastBleGeneration || !bleMidiSubscribed()) {
    lastBleGeneration = generation;
    bleNote = NO_NOTE;
    bleProgramSent = false;
    bleNotesCleared = false;
    bleResponseLength = 0;
    if (!bleMidiSubscribed()) return;
  }
  if (bleResponseLength && sendBleMidiSysEx(bleResponse, bleResponseLength)) {
    bleResponseLength = 0;
  }
  if (!bleResponseLength) {
    uint8_t request[OpenPipeConfig::MAX_FRAME];
    size_t requestLength = 0;
    if (readBleMidiSysEx(request, sizeof(request), requestLength)) {
      OpenPipeConfig::processBleSysEx(request, requestLength, bleResponse,
                                     sizeof(bleResponse), bleResponseLength);
    }
  }
  if (!bleProgramSent) {
    if (!sendBleMidi(0xC0, MIDI_PROGRAM, 0)) return;
    bleProgramSent = true;
  }
  if (!bleNotesCleared) {
    if (!sendBleMidi(0xB0, 123, 0)) return;
    bleNotesCleared = true;
  }
  if (note == bleNote) return;
  if (bleNote != NO_NOTE) {
    if (!sendBleMidi(0x80, bleNote, 0)) return;
    bleNote = NO_NOTE;
  }
  if (note != NO_NOTE && sendBleMidi(0x90, note, 127)) bleNote = note;
}

void setup() {
  Serial.begin(115200);
  TinyUSBDevice.detach();
  TinyUSBDevice.setProductDescriptor("OpenPipe2026 nRF");
  usbMidi.setStringDescriptor("OpenPipe2026 nRF");
  if (!usbMidi.begin()) Serial.println("OpenPipe: USB MIDI initialization failed");
  delay(500);
  TinyUSBDevice.attach();
  Mpr121.config();
  OpenPipeConfig::begin(FINGERING, OpenPipeConfig::XIAO_NRF52840_PLUS_MIDI);
  OpenPipeConfig::setAudioStatus(OpenPipeConfig::AUDIO_UNSUPPORTED);
  currentFingering = OpenPipeConfig::current();
  Mpr121.setFingering(currentFingering);
  if (OpenPipeConfig::settingsStorageReady()) startBleMidi();
  else Serial.println("OpenPipe: BLE disabled to protect existing settings storage");
}

void loop() {
  static uint8_t note = NO_NOTE;
  OpenPipeConfig::poll();
  const uint8_t requestedFingering = OpenPipeConfig::current();
  if (currentFingering != requestedFingering) {
    currentFingering = requestedFingering;
    Mpr121.setFingering(currentFingering);
  }
  if (micros() - lastTouchPoll >= 1000) {
    lastTouchPoll = micros();
    OpenPipeConfig::setTouchMask(Mpr121.readFingers());
    note = FINGERING_USES_ON_SENSOR[currentFingering] && !Mpr121.isON() ? NO_NOTE : Mpr121.note;
  }
  serviceUsb(note);
  serviceBle(note);
}
