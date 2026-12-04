#pragma once

#include <stddef.h>
#include "Samples.h"
#include <OpenPipeConfig.h>

OpenPipeConfig::AudioStatus beginChanterAudio(uint8_t tonic, const AudioBank &bank);
void serviceChanterAudio(uint8_t note, bool droneOn);
void setChanterControls(uint16_t master, uint16_t expression);
void setChanterDroneTonic(uint8_t tonic, const AudioBank &bank);
void setChanterBank(uint8_t tonic, const AudioBank &bank);
