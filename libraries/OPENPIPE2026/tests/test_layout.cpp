// Original OpenPipe by Xulio Coira / OpenPipe Labs; see project README for credits.
#include <cassert>
#include <cstring>
#include <EEPROM.h>
#include <Adafruit_TinyUSB.h>
FakeEEPROM EEPROM;
FakeUSB TinyUSBDevice;
Adafruit_USBD_MIDI usbMidi;
#include "../src/OpenPipeConfig.cpp"

using namespace OpenPipeConfig;
void command(uint8_t type, uint8_t argument = 0) {
  const uint8_t data[] = {0xf0, 0x7d, 'O', 'P', 0x26, 1, type, 1, argument, 0xf7};
  receive(data, sizeof(data));
}

int main() {
  const SavedPreset old{STORAGE_MAGIC, nameHash(fingerings[FINGERING_OHMI_HIGHLAND].name)};
  EEPROM.put(0, old);
  begin(FINGERING_GAITA_GALEGA, XIAO_MIDI);
  assert(current() == FINGERING_OHMI_HIGHLAND && layout == NONE);
  command(LAYOUT_GET);
  assert(reply[8] == 0 && reply[12] == NONE);

  command(LAYOUT_SET, STANDARD);
  assert(reply[8] == 0 && current() == FINGERING_GAITA_GALEGA && layout == STANDARD);
  command(APPLY, FINGERING_OHMI_HIGHLAND);
  assert(reply[8] == 1 && current() == FINGERING_GAITA_GALEGA);
  command(APPLY, FINGERING_OHMI_HIGHLAND_7_HOLE);
  assert(reply[8] == 0 && current() == FINGERING_OHMI_HIGHLAND_7_HOLE);
  command(SAVE);
  begin(FINGERING_GAITA_GALEGA, XIAO_MIDI);
  assert(layout == STANDARD && current() == FINGERING_OHMI_HIGHLAND_7_HOLE);

  EEPROM.success = false;
  command(LAYOUT_SET, OHMI);
  assert(reply[8] == 2 && layout == STANDARD && current() == FINGERING_OHMI_HIGHLAND_7_HOLE);
  EEPROM.success = true;
  begin(FINGERING_GAITA_GALEGA, XIAO_MIDI);
  assert(layout == STANDARD && current() == FINGERING_OHMI_HIGHLAND_7_HOLE);
  command(LAYOUT_SET, OHMI);
  assert(reply[8] == 0 && current() == FINGERING_OHMI_HIGHLAND);
  command(APPLY, FINGERING_GAITA_GALEGA);
  assert(reply[8] == 1 && current() == FINGERING_OHMI_HIGHLAND);
  command(LAYOUT_SET, 2);
  assert(reply[8] == 1 && layout == OHMI);
  begin(FINGERING_GAITA_GALEGA, XIAO_MIDI);
  assert(layout == OHMI && current() == FINGERING_OHMI_HIGHLAND);
}
