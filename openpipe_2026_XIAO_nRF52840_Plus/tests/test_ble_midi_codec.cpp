#include "../BleMidiCodec.h"
#include <assert.h>
#include <string.h>

int main() {
  using namespace BleMidiCodec;
  uint8_t input[MAX_PACKET]{}, output[MAX_PACKET]{};
  Packet packets[5]{};
  size_t outputLength = 0;
  for (size_t length = 2; length <= MAX_PACKET; ++length) {
    input[0] = 0xF0;
    for (size_t i = 1; i < length - 1; ++i) input[i] = i & 0x7F;
    input[length - 1] = 0xF7;
    const size_t count = encodeSysEx(input, length, 0x1234, packets, 5);
    assert(count > 0 && count <= 5);
    assert(packets[0].bytes[0] == 0xA4 && packets[0].bytes[1] == 0xB4);
    assert(packets[0].bytes[2] == 0xF0);
    assert(packets[count - 1].bytes[packets[count - 1].length - 1] == 0xF7);
    assert(packets[count - 1].bytes[packets[count - 1].length - 2] == 0xB4);
    SysExDecoder decoder;
    for (size_t i = 0; i < count; ++i) {
      assert(packets[i].length <= ATT_PACKET);
      assert(decoder.push(packets[i], output, sizeof(output), outputLength) == (i == count - 1));
    }
    assert(outputLength == length && memcmp(input, output, length) == 0);
  }
  input[1] = 0xFF;
  assert(encodeSysEx(input, MAX_PACKET, 0, packets, 5) == 0);
  input[1] = 1;
  assert(encodeSysEx(input, MAX_PACKET, 0, packets, 1) == 0);
  assert(encodeSysEx(input, 1, 0, packets, 5) == 0);

  const uint8_t example[] = {0x80, 0x80, 0xF0, 0x7D, 0x4F, 0x80, 0xF7};
  Packet packet{};
  packet.length = sizeof(example);
  memcpy(packet.bytes, example, sizeof(example));
  SysExDecoder decoder;
  assert(decoder.push(packet, output, sizeof(output), outputLength));
  const uint8_t expected[] = {0xF0, 0x7D, 0x4F, 0xF7};
  assert(outputLength == sizeof(expected) && memcmp(output, expected, sizeof(expected)) == 0);
  assert(!decoder.push(packet, output, 3, outputLength));
  packet.bytes[0] = 0;
  assert(!decoder.push(packet, output, sizeof(output), outputLength));
}
