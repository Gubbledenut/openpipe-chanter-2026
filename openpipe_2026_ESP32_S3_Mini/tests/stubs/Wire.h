// Original OpenPipe by Xulio Coira / OpenPipe Labs; see project README for credits.
#pragma once
#include <cstdint>
extern bool dacPresent;
struct FakeWire {
  void beginTransmission(uint8_t) {}
  int endTransmission() { return dacPresent ? 0 : 2; }
};
extern FakeWire Wire;
