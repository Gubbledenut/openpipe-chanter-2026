#pragma once

#include <stddef.h>
#include "Samples.h"

void beginChanterAudio(uint8_t tonic, const AudioSample *samples,
                      size_t sampleCount, const AudioSample *droneBank,
                      bool classicHighland);
void serviceChanterAudio(uint8_t note, bool droneOn);
void setChanterControls(uint16_t master, uint16_t expression);
void setChanterDroneTonic(uint8_t tonic, const AudioSample *droneBank, bool classicHighland);
