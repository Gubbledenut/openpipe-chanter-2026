// Pico 2 W BLE MIDI transport.
#include "BleMidi.h"

#include <BLE.h>
#include <BluetoothLock.h>
#include <btstack.h>

namespace {
constexpr char SERVICE_UUID[] = "03B80E5A-EDE8-4B33-A751-6CE34EC4C700";
constexpr char CHARACTERISTIC_UUID[] = "7772E5DB-3868-4112-A1A9-F2669D106BF3";
constexpr size_t PACKET_SIZE = 20;
constexpr size_t QUEUE_SIZE = 16;
constexpr size_t RX_PACKET_SIZE = 64;

struct Packet {
  uint8_t length;
  uint8_t data[RX_PACKET_SIZE];
};

class MidiCharacteristic : public BLECharacteristic, public BLECharacteristicCallbacks {
 public:
  MidiCharacteristic()
      : BLECharacteristic(BLEUUID(CHARACTERISTIC_UUID),
                          BLERead | BLEWrite | BLEWriteWithoutResponse | BLENotify) {
    setCallbacks(this);
  }

  bool subscribed() {
    BluetoothLock lock;
    const bool current = _notificationEnabled && con_handle;
    if (wasSubscribed && !current) {
      txHead = txCount = rxHead = rxCount = 0;
      ++generation;
    }
    wasSubscribed = current;
    return current;
  }

  bool send(const Packet *packets, size_t count) {
    BluetoothLock lock;
    if (!_notificationEnabled || !con_handle || count > QUEUE_SIZE - txCount) return false;
    for (size_t i = 0; i < count; ++i) {
      tx[(txHead + txCount) % QUEUE_SIZE] = packets[i];
      ++txCount;
    }
    if (!sending) schedule();
    return true;
  }

  bool receive(Packet &packet) {
    BluetoothLock lock;
    if (!rxCount) return false;
    packet = rx[rxHead];
    rxHead = (rxHead + 1) % QUEUE_SIZE;
    --rxCount;
    return true;
  }

  bool takeError() {
    BluetoothLock lock;
    bool result = error;
    error = false;
    return result;
  }

  void onWrite(BLECharacteristic *c) override {
    const size_t length = c->valueLen();
    if (length < 2 || length > RX_PACKET_SIZE || rxCount == QUEUE_SIZE) {
      error = true;
      rxHead = rxCount = 0;
      ++generation;
      return;
    }
    Packet &packet = rx[(rxHead + rxCount) % QUEUE_SIZE];
    packet.length = length;
    memcpy(packet.data, c->valueData(), length);
    ++rxCount;
  }

 protected:
  void disconnected() override {
    BLECharacteristic::disconnected();
    txHead = txCount = rxHead = rxCount = 0;
    sending = false;
    wasSubscribed = false;
    ++generation;
  }

 public:
  uint32_t connectionGeneration() {
    BluetoothLock lock;
    return generation;
  }

 private:
  void schedule() {
    if (!txCount || !_notificationEnabled || !con_handle) return;
    auto *callback = static_cast<btstack_context_callback_registration_t *>(_canSend);
    callback->callback = sendCallback;
    callback->context = this;
    sending = true;
    if (att_server_register_can_send_now_callback(callback, con_handle) != ERROR_CODE_SUCCESS) {
      sending = false;
      txHead = txCount = 0;
      error = true;
      ++generation;
    }
  }

  static void sendCallback(void *context) {
    auto *self = static_cast<MidiCharacteristic *>(context);
    self->sending = false;
    if (!self->_notificationEnabled || !self->con_handle || !self->txCount) return;
    Packet &packet = self->tx[self->txHead];
    if (att_server_notify(self->con_handle, self->_valueHandle, packet.data, packet.length)
        != ERROR_CODE_SUCCESS) {
      self->error = true;
      self->txHead = self->txCount = 0;
      ++self->generation;
      return;
    }
    self->txHead = (self->txHead + 1) % QUEUE_SIZE;
    --self->txCount;
    self->schedule();
  }

  Packet tx[QUEUE_SIZE]{}, rx[QUEUE_SIZE]{};
  size_t txHead = 0, txCount = 0, rxHead = 0, rxCount = 0;
  bool sending = false, error = false, wasSubscribed = false;
  uint32_t generation = 0;
};

class ServerCallbacks : public BLEServerCallbacks {
  void onDisconnect(BLEServer *) override {
    gap_advertisements_enable(1);
  }
};

MidiCharacteristic characteristic;
BLEService service{BLEUUID(SERVICE_UUID)};
ServerCallbacks serverCallbacks;
uint8_t incoming[64];
size_t incomingLength = 0;
bool incomingActive = false;
uint32_t previousGeneration = 0;

bool append(uint8_t value) {
  if (incomingLength == sizeof(incoming)) {
    incomingActive = false;
    incomingLength = 0;
    return false;
  }
  incoming[incomingLength++] = value;
  return true;
}

bool decode(const Packet &packet, uint8_t *output, size_t capacity, size_t &length) {
  if (packet.length < 2 || !(packet.data[0] & 0x80)) return false;
  size_t index = (packet.data[1] & 0x80) ? 2 : 1;
  bool timestamp = true;
  while (index < packet.length) {
    uint8_t byte = packet.data[index++];
    if (!(byte & 0x80)) {
      if (incomingActive) append(byte);
      timestamp = false;
      continue;
    }
    timestamp = !timestamp;
    if (timestamp) continue;
    if (byte == 0xF0) {
      incomingLength = 0;
      incomingActive = true;
      append(byte);
    } else if (byte == 0xF7 && incomingActive) {
      const bool complete = append(byte) && incomingLength <= capacity;
      if (complete) {
        memcpy(output, incoming, incomingLength);
        length = incomingLength;
      }
      incomingLength = 0;
      incomingActive = false;
      return complete;
    } else if (incomingActive) {
      incomingLength = 0;
      incomingActive = false;
    }
  }
  return false;
}
}

void startBleMidi() {
  BLE.begin("OpenPipe Pico 2W");
  service.addCharacteristic(&characteristic);
  BLE.server()->addService(&service);
  BLE.server()->setCallbacks(&serverCallbacks);
  BLE.startAdvertising();
}

bool bleMidiSubscribed() {
  return characteristic.subscribed();
}

uint32_t bleMidiGeneration() {
  return characteristic.connectionGeneration();
}

bool sendBleMidi(uint8_t status, uint8_t first, uint8_t second) {
  const uint16_t timestamp = millis() & 0x1FFF;
  Packet packet{};
  packet.length = ((status & 0xF0) == 0xC0 || (status & 0xF0) == 0xD0) ? 4 : 5;
  packet.data[0] = 0x80 | ((timestamp >> 7) & 0x3F);
  packet.data[1] = 0x80 | (timestamp & 0x7F);
  packet.data[2] = status;
  packet.data[3] = first;
  packet.data[4] = second;
  return characteristic.send(&packet, 1);
}

bool readBleMidiSysEx(uint8_t *data, size_t capacity, size_t &length) {
  length = 0;
  if (!data || !capacity) return false;
  const uint32_t generation = characteristic.connectionGeneration();
  if (generation != previousGeneration) {
    previousGeneration = generation;
    incomingLength = 0;
    incomingActive = false;
  }
  Packet packet;
  while (characteristic.receive(packet)) {
    if (decode(packet, data, capacity, length)) return true;
  }
  return false;
}

bool sendBleMidiSysEx(const uint8_t *data, size_t length) {
  if (!data || length < 2 || length > 64 || data[0] != 0xF0 || data[length - 1] != 0xF7) return false;
  const uint16_t timestamp = millis() & 0x1FFF;
  const uint8_t header = 0x80 | ((timestamp >> 7) & 0x3F);
  const uint8_t low = 0x80 | (timestamp & 0x7F);
  Packet packets[5]{};
  size_t count = 0, offset = 0;
  while (offset < length) {
    Packet &packet = packets[count++];
    packet.data[packet.length++] = header;
    if (offset == 0) {
      packet.data[packet.length++] = low;
      packet.data[packet.length++] = data[offset++];
    }
    while (offset < length - 1 && packet.length < PACKET_SIZE) {
      packet.data[packet.length++] = data[offset++];
    }
    if (offset == length - 1 && packet.length <= PACKET_SIZE - 2) {
      packet.data[packet.length++] = low;
      packet.data[packet.length++] = data[offset++];
    }
  }
  return characteristic.send(packets, count);
}

void reportBleMidiErrors() {
  if (characteristic.takeError()) Serial.println("BLE MIDI packet lost");
}
