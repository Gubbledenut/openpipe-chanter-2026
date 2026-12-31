// Original OpenPipe by Xulio Coira / OpenPipe Labs; see project README for credits.
/**
 * Copyright (c) 2017 OpenPipe Labs. <openpipelabs@gmail.com>. All rights reserved.
 *
 * 
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#ifndef OPENPIPE2026_MPR121_H
#define OPENPIPE2026_MPR121_H
#include <stdint.h>

class Mpr121Class
{
public:
	unsigned char note;
	unsigned char drone_note;
	Mpr121Class();
	void config(bool sequential = false, bool singleSwitch = false, uint8_t buttonCount = 3);
    bool readSwitches(uint8_t &pressed);
	void power(char vcc_pin, char gnd_pin);
	void setFingering(int fing);
	int readFingers();
#if defined(ARDUINO_WAVESHARE_ESP32_S3_ZERO) || defined(ARDUINO_SEEED_XIAO_RP2040)
    bool sequentialLayout() const { return sequentialPins; }
    bool padLevels(uint8_t *levels);
    bool setPadThresholds(const uint8_t *values, bool recalibrate);
    uint32_t readErrors = 0;
    bool lastReadOK = false;
#endif
	void printFingers();
	char isON(void);

private:
	bool sequentialPins = false;
    uint8_t switchMask = 0;
    int fingering;
	unsigned long * fingering_table;
	unsigned int fingers;
	unsigned int control;
	void mpr121QuickConfig(void);
	char mpr121Read(unsigned char address);
	void mpr121Write(unsigned char address, unsigned char data);
	unsigned char fingersToNote(unsigned int touch);
};

// E5 is read for every preset. Fingerings.h lists its role for each preset.
extern Mpr121Class Mpr121;

#endif
