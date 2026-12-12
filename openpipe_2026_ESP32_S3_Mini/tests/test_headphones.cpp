// Original OpenPipe by Xulio Coira / OpenPipe Labs; see project README for credits.
#include <cassert>
#include <cstdint>
#include <limits>
#include "Wire.h"
#include "ESP_I2S.h"

bool dacPresent = false, codecBegins = true, codecConfigures = true, nonzeroAudio = false;
int resetLevel = -1, audioBegins = 0, audioEnds = 0, writeResult = ESP_OK;
size_t writeLimit = std::numeric_limits<size_t>::max(), writtenTotal = 0;
FakeWire Wire;

#include "../Headphones.cpp"

int main() {
  const int16_t pcm[] = {20000, 20000};
  const AudioSample sample{pcm, 2, 440.0f};
  const ChanterSample notes[] = {{sample, 69}};
  const AudioBank bank{notes, 1, &sample};

  holdHeadphonesInReset();
  assert(resetLevel == LOW);
  assert(beginHeadphones(69, bank) == OpenPipeConfig::AUDIO_NOT_DETECTED);
  assert(audioBegins == 0);

  dacPresent = true;
  codecBegins = false;
  assert(beginHeadphones(69, bank) == OpenPipeConfig::AUDIO_SETUP_FAILED);
  assert(audioBegins == 0);
  codecBegins = true;
  codecConfigures = false;
  assert(beginHeadphones(69, bank) == OpenPipeConfig::AUDIO_SETUP_FAILED);
  assert(audioEnds == 1);
  codecConfigures = true;
  assert(beginHeadphones(69, bank) == OpenPipeConfig::AUDIO_READY);

  setHeadphoneControls(1023, 512);
  writeResult = ESP_ERR_TIMEOUT;
  assert(serviceHeadphones(69, true));
  assert(writtenTotal == 0);
  writeResult = ESP_OK;
  writeLimit = 64;
  for (int i = 0; i < 8; ++i) assert(serviceHeadphones(69, true));
  assert(writtenTotal == 128 * sizeof(uint32_t));
  assert(nonzeroAudio);
  writeResult = ESP_ERR_INVALID_STATE;
  assert(!serviceHeadphones(69, true));
  assert(audioEnds == 2);
}
