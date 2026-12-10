#include "BleMidi.h"

#include <BLE.h>
#include <USBCDC.h>

#if !ARDUINO_USB_CDC_ON_BOOT
extern USBCDC usbSerial;
#endif

namespace {
constexpr char BLE_MIDI_NAME[] = "OpenPipe";
constexpr char BLE_MIDI_SERVICE_UUID[] = "03B80E5A-EDE8-4B33-A751-6CE34EC4C700";
constexpr char BLE_MIDI_CHARACTERISTIC_UUID[] = "7772E5DB-3868-4112-A1A9-F2669D106BF3";

BLECharacteristic midiCharacteristic;
bool midiReady = false;

void reportBleFailure(const char *message) {
#if ARDUINO_USB_CDC_ON_BOOT
  Serial.println(message);
#else
  usbSerial.println(message);
#endif
}
}

bool startBleMidi() {
  if (!BLE.begin(BLE_MIDI_NAME)) {
    reportBleFailure("BLE MIDI initialization failed");
    return false;
  }

  BLEServer server = BLE.createServer();
  if (!server) {
    reportBleFailure("BLE MIDI server creation failed");
    return false;
  }
  server.advertiseOnDisconnect(true);

  BLEService service = server.createService(BLEUUID(BLE_MIDI_SERVICE_UUID));
  if (!service) {
    reportBleFailure("BLE MIDI service creation failed");
    return false;
  }

  midiCharacteristic = service.createCharacteristic(
      BLEUUID(BLE_MIDI_CHARACTERISTIC_UUID),
      BLEProperty::WriteNR | BLEProperty::Notify,
      BLEPermission::WriteOpen);
  if (!midiCharacteristic) {
    reportBleFailure("BLE MIDI characteristic creation failed");
    return false;
  }

  if (!server.start()) {
    reportBleFailure("BLE MIDI GATT server failed to start");
    return false;
  }

  BLEAdvertising advertising = server.getAdvertising();
  advertising.addServiceUUID(BLEUUID(BLE_MIDI_SERVICE_UUID));
  if (!advertising.start()) {
    reportBleFailure("BLE MIDI advertising failed to start");
    return false;
  }

  midiReady = true;
  return true;
}

bool bleMidiReady() {
  return midiReady;
}

bool bleMidiSubscribed() {
  return midiReady && midiCharacteristic.getSubscribedCount() > 0;
}

bool sendBleMidi(uint8_t status, uint8_t first, uint8_t second) {
  if (!bleMidiSubscribed()) return false;

  const uint16_t timestamp = millis() & 0x1FFF;
  uint8_t packet[] = {
      uint8_t(0x80 | ((timestamp >> 7) & 0x3F)),
      uint8_t(0x80 | (timestamp & 0x7F)),
      status,
      first,
      second};
  const uint8_t messageLength = (status & 0xF0) == 0xC0 || (status & 0xF0) == 0xD0 ? 2 : 3;
  return bool(midiCharacteristic.notify(packet, 2 + messageLength));
}
