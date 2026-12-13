// Original OpenPipe by Xulio Coira / OpenPipe Labs; see project README for credits.
#pragma once

#include <stddef.h>
#include "Samples.h"
#include <OpenPipeConfig.h>

OpenPipeConfig::AudioStatus beginChanterAudio(uint8_t tonic, const AudioBank &bank);
void serviceChanterAudio(uint8_t note, bool droneOn);
void setChanterControls(uint16_t master, uint16_t expression);
void setChanterBank(uint8_t tonic, const AudioBank &bank, int8_t transpose = 0, uint8_t droneNote = OpenPipeConfig::NONE);
