// Original OpenPipe by Xulio Coira / OpenPipe Labs; see project README for credits.
#pragma once
#include <cstdint>
struct Adafruit_USBD_MIDI {
  bool writePacket(uint8_t *) { return true; }
  bool readPacket(uint8_t *) { return false; }
};
struct FakeUSB { bool mounted() { return true; } };
extern FakeUSB TinyUSBDevice;
