// Original OpenPipe by Xulio Coira / OpenPipe Labs; see project README for credits.
#pragma once
#include <cstddef>
#include <cstdint>

using esp_err_t = int;
constexpr int ESP_OK = 0;
constexpr int ESP_ERR_TIMEOUT = 1;
constexpr int ESP_ERR_INVALID_STATE = 2;
constexpr int I2S_MODE_STD = 0;
constexpr int I2S_DATA_BIT_WIDTH_16BIT = 16;
constexpr int I2S_SLOT_MODE_STEREO = 2;
extern int audioBegins, audioEnds, writeResult;
extern size_t writeLimit, writtenTotal;
extern bool nonzeroAudio;
class I2SClass {
 public:
  void setPins(int, int, int) {}
  bool begin(int, unsigned, int, int) { ++audioBegins; return true; }
  bool end() { ++audioEnds; return true; }
  int txChan() { return 1; }
};
inline esp_err_t i2s_channel_write(int, const void *data, size_t size, size_t *written, int) {
  if (writeResult != ESP_OK) { *written = 0; return writeResult; }
  *written = size < writeLimit ? size : writeLimit;
  const auto *bytes = static_cast<const uint8_t *>(data);
  for (size_t i = 0; i < *written; ++i) nonzeroAudio |= bytes[i] != 0;
  writtenTotal += *written;
  return ESP_OK;
}
