// Original OpenPipe by Xulio Coira / OpenPipe Labs; see project README for credits.
#pragma once
#include <cstring>
struct FakeEEPROM {
  unsigned char data[64]{};
  bool success = true;
  void begin(size_t) {}
  template <typename T> void get(int offset, T &value) { memcpy(&value, data + offset, sizeof(T)); }
  template <typename T> void put(int offset, const T &value) { memcpy(data + offset, &value, sizeof(T)); }
  bool commit() { return success; }
};
extern FakeEEPROM EEPROM;
