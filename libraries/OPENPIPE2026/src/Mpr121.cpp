// Original OpenPipe by Xulio Coira / OpenPipe Labs; see project README for credits.
#include "FingeringMatch.h"
// Adapted from the OpenPipe Arduino Library, copyright 2017 OpenPipe Labs.
// Xulio Coira, original OpenPipe project.
// Modified for OPENPIPE2026 Teensy and XIAO, 2026-11-28. GPL-3.0-or-later.
// See Mpr121.h for the original copyright notice and LICENSE for license terms.

#include <Arduino.h>

#include <Wire.h>       // I2C LIBRARY FOR MPR121
#include "Fingerings.h"
#include "Mpr121.h"

/*
    MPR121.h
	April 8, 2010
	by: Jim Lindblom
*/

// MPR121 Register Defines
#define MHD_R	0x2B
#define NHD_R	0x2C
#define	NCL_R 	0x2D
#define	FDL_R	0x2E
#define	MHD_F	0x2F
#define	NHD_F	0x30
#define	NCL_F	0x31
#define	FDL_F	0x32
#define	ELE0_T	0x41
#define	ELE0_R	0x42
#define	ELE1_T	0x43
#define	ELE1_R	0x44
#define	ELE2_T	0x45
#define	ELE2_R	0x46
#define	ELE3_T	0x47
#define	ELE3_R	0x48
#define	ELE4_T	0x49
#define	ELE4_R	0x4A
#define	ELE5_T	0x4B
#define	ELE5_R	0x4C
#define	ELE6_T	0x4D
#define	ELE6_R	0x4E
#define	ELE7_T	0x4F
#define	ELE7_R	0x50
#define	ELE8_T	0x51
#define	ELE8_R	0x52
#define	ELE9_T	0x53
#define	ELE9_R	0x54
#define	ELE10_T	0x55
#define	ELE10_R	0x56
#define	ELE11_T	0x57
#define	ELE11_R	0x58
#define	FIL_CFG	0x5D
#define	ELE_CFG	0x5E
#define GPIO_CTRL0	0x73
#define	GPIO_CTRL1	0x74
#define GPIO_DATA	0x75
#define	GPIO_DIR	0x76
#define	GPIO_EN		0x77
#define	GPIO_SET	0x78
#define	GPIO_CLEAR	0x79
#define	GPIO_TOGGLE	0x7A
#define	ATO_CFG0	0x7B
#define	ATO_CFGU	0x7D
#define	ATO_CFGL	0x7E
#define	ATO_CFGT	0x7F


// Global Constants
#define TOU_THRESH	0x01
#define	REL_THRESH	0x01

Mpr121Class Mpr121;

Mpr121Class::Mpr121Class(){

}

void Mpr121Class::config(bool sequential, bool singleSwitch, uint8_t buttonCount){
  sequentialPins = sequential;
  switchMask = sequential ? (((1u << (buttonCount < 3 ? buttonCount : 3)) - 1u) << 5) : singleSwitch ? 0x80 : 0;

  Wire.begin();
  if (sequentialPins || switchMask) mpr121Write(ELE_CFG, 0);
  mpr121QuickConfig();
}

// ELE9..11 are GPIO5..7, active low. Never turn a failed read into a press.
bool Mpr121Class::readSwitches(uint8_t &pressed) {
  if (!switchMask) return false;
  Wire.beginTransmission(0x5A);
  Wire.write(uint8_t(GPIO_DATA));
  if (Wire.endTransmission(false) || Wire.requestFrom(uint8_t(0x5A),uint8_t(1)) != 1) return false;
  pressed = (~Wire.read() & switchMask) >> (sequentialPins ? 5 : 7);
  return true;

}

void Mpr121Class::power(char vcc_pin, char gnd_pin){

  pinMode(gnd_pin, OUTPUT);
  pinMode(vcc_pin, OUTPUT);

  digitalWrite(gnd_pin, LOW);
  digitalWrite(vcc_pin, LOW);
  delay(500);
  digitalWrite(vcc_pin, HIGH);

}

void Mpr121Class::setFingering(int fing){

  fingering=fing;
  fingering_table=fingerings[fing].table;
  drone_note=fingering_table[2];

}

// Reads MPR121 electrodes and sort them in openpipe board order
// Updates fingers,control and note variables
int  Mpr121Class::readFingers(){

  Wire.beginTransmission(0x5A);
  Wire.write(uint8_t{0});  // Start at the touch status registers.
  if (Wire.endTransmission(false) != 0 ||
      Wire.requestFrom(uint8_t{0x5A}, uint8_t{2}) != 2) {
#if defined(ARDUINO_WAVESHARE_ESP32_S3_ZERO) || defined(ARDUINO_SEEED_XIAO_RP2040)
    ++readErrors;
    lastReadOK = false;
#endif
    fingers = 0;
    control = 0;
    note = 0xFF;
    return 0;
  }

#if defined(ARDUINO_WAVESHARE_ESP32_S3_ZERO) || defined(ARDUINO_SEEED_XIAO_RP2040)
  lastReadOK = true;
#endif
  const uint8_t buffer[] = {static_cast<uint8_t>(Wire.read()),
                            static_cast<uint8_t>(Wire.read())};

  if (sequentialPins) {
    const unsigned int pads = buffer[0] | (unsigned(buffer[1]) << 8);
    const bool four = fingering == FINGERING_4_HOLE_HIGHLAND ||
      fingering == FINGERING_OH_4_C || fingering == FINGERING_OH_4_D;
    const unsigned int logical = openPipeSequentialMask(pads, four);
    fingers = logical & 0xff;
    control = logical >> 10;
    note = fingersToNote(logical);
    return logical;
  }
  // SORT MPR121 ELECTRODES
  fingers=   ((buffer[0]&(1<<0))>>0) |
    ((buffer[0]&(1<<1))>>0) |
    ((buffer[0]&(1<<2))>>0) |
    ((buffer[0]&(1<<4))>>1) |
    ((buffer[0]&(1<<7))>>3) |
    ((buffer[0]&(1<<6))>>1) |
    ((buffer[1]&(1<<2))<<4) |
    ((buffer[1]&(1<<1))<<6) |
    ((buffer[1]&(1<<3))<<5);

  // E5 is bit 0 of control and bit 10 of the combined touch word.
  control=(buffer[0]&(1<<5))>>5;
  control|=(buffer[0]&(1<<3))>>2;
  control|=(buffer[1]&(1<<0))<<2;

  const unsigned int touch = fingers | (control << 10);
  note = fingersToNote(touch);
  return touch;

}

char Mpr121Class::isON(void){

  return control&(1);

}

unsigned char Mpr121Class::fingersToNote(unsigned int touch) {
  // A dedicated T2 note takes priority. Other fingerings allow either bell position.
  if (fingering == FINGERING_SINGLE_HOLE_RECORDER && (touch & 0x400)) {
    const uint8_t bell = openPipeNoteForTouch(single_hole_bell, touch);
    if (bell != 0xFF) return bell;
  }
  return openPipeNoteForTouch(fingering_table, touch);
}

void Mpr121Class::printFingers(void){

    for (int i=8; i>=0; i--){
      if (fingers&(1<<i)) Serial.print("*");
      else Serial.print("O");
    }
    Serial.print(" ");
    for (int i=2; i>=0; i--){
      if (control&(1<<i)) Serial.print("*");
      else Serial.print("O");
    }

}

// read one MPR121 register at 'address'
// return the register content
char Mpr121Class::mpr121Read(unsigned char address)
{

  char data=0;

  Wire.beginTransmission(0x5A);  // begin communication with the MPR121 on I2C address 0x5A
  Wire.write(address);            // sets the register pointer
  Wire.requestFrom(0x5A, 1);     // request for the MPR121 to send you a single byte

  // check to see if we've received the byte over I2C
  if(1 <= Wire.available())
  {
    data = Wire.read();
  }

  Wire.endTransmission();        // ends communication

  return data;  // return the received data

}

// write one MPR121 register with 'data' at 'address'
void Mpr121Class::mpr121Write(unsigned char address, unsigned char data)
{

  Wire.beginTransmission(0x5A);  // begin communication with the MPR121 on I2C address 0x5A
  Wire.write(address);            // sets the register pointer
  Wire.write(data);               // sends data to be stored
  Wire.endTransmission();        // ends communication

}

// configure all MPR121 registers as described in AN3944
void Mpr121Class::mpr121QuickConfig(void)
{

  // Section A
  // This group controls filtering when data is > baseline.
  mpr121Write(MHD_R, 0x01);
  mpr121Write(NHD_R, 0x01);
  mpr121Write(NCL_R, 0x00);
  mpr121Write(FDL_R, 0x00);

  // Section B
  // This group controls filtering when data is < baseline.
  mpr121Write(MHD_F, 0x01);
  mpr121Write(NHD_F, 0x01);
  mpr121Write(NCL_F, 0xFF);
  mpr121Write(FDL_F, 0x02);

  // Section C
  // This group sets touch and release thresholds for each electrode
  mpr121Write(ELE0_T, TOU_THRESH);
  mpr121Write(ELE0_R, REL_THRESH);
  mpr121Write(ELE1_T, TOU_THRESH);
  mpr121Write(ELE1_R, REL_THRESH);
  mpr121Write(ELE2_T, TOU_THRESH);
  mpr121Write(ELE2_R, REL_THRESH);
  mpr121Write(ELE3_T, TOU_THRESH);
  mpr121Write(ELE3_R, REL_THRESH);
  mpr121Write(ELE4_T, TOU_THRESH);
  mpr121Write(ELE4_R, REL_THRESH);
  mpr121Write(ELE5_T, TOU_THRESH);
  mpr121Write(ELE5_R, REL_THRESH);

  mpr121Write(ELE6_T, TOU_THRESH);
  mpr121Write(ELE6_R, REL_THRESH);
  mpr121Write(ELE7_T, TOU_THRESH);
  mpr121Write(ELE7_R, REL_THRESH);
  mpr121Write(ELE8_T, TOU_THRESH);
  mpr121Write(ELE8_R, REL_THRESH);
  mpr121Write(ELE9_T, TOU_THRESH);
  mpr121Write(ELE9_R, REL_THRESH);
  mpr121Write(ELE10_T, TOU_THRESH);
  mpr121Write(ELE10_R, REL_THRESH);
  mpr121Write(ELE11_T, TOU_THRESH);
  mpr121Write(ELE11_R, REL_THRESH);

  // Section D
  // Set the Filter Configuration
  // Set ESI2
  //mpr121Write(FIL_CFG, 0x04);
  mpr121Write(FIL_CFG, 0x00);

  // Section E
  // Electrode Configuration
  if (sequentialPins || switchMask) {
    // NXP AN3894: input with pull-up requires both control bits set.
    mpr121Write(GPIO_DIR, 0);
    mpr121Write(GPIO_CTRL0, switchMask);
    mpr121Write(GPIO_CTRL1, switchMask);
    mpr121Write(GPIO_EN, switchMask);
  } else {
    mpr121Write(ELE_CFG, 0x0C);
  }

  // Section F
  // Enable Auto Config and auto Reconfig @3.3V
  mpr121Write(ATO_CFG0, 0x0B);
  mpr121Write(ATO_CFGU, 0xC9);  // USL = (Vdd-0.7)/vdd*256
  mpr121Write(ATO_CFGL, 0x83);  // LSL = 0.65*USL
  mpr121Write(ATO_CFGT, 0xB5);  // Target = 0.9*USL
  if (sequentialPins || switchMask) mpr121Write(ELE_CFG, sequentialPins ? 9 : 11);

}

#if defined(ARDUINO_WAVESHARE_ESP32_S3_ZERO) || defined(ARDUINO_SEEED_XIAO_RP2040)
static bool readPadRegisters(uint8_t first, uint8_t *data, uint8_t count) {
  Wire.beginTransmission(0x5A);
  Wire.write(first);
  if (Wire.endTransmission(false) || Wire.requestFrom(uint8_t(0x5A),count)!=count) return false;
  for (uint8_t i=0;i<count;++i) data[i]=Wire.read();
  return true;
}

bool Mpr121Class::padLevels(uint8_t *levels) {
  uint8_t filtered[24], baseline[12];
  if (!readPadRegisters(0x04,filtered,24) || !readPadRegisters(0x1E,baseline,12)) return false;
  for (unsigned i=0;i<12;++i) {
    const int drop=int(baseline[i])*4 - (filtered[2*i] | ((filtered[2*i+1]&3)<<8));
    levels[i]=constrain(drop,0,127);
  }
  return true;
}

static bool writePadRegisters(uint8_t first,const uint8_t *values,uint8_t count) {
  Wire.beginTransmission(0x5A);
  Wire.write(first);
  Wire.write(values,count);
  return Wire.endTransmission()==0;
}

bool Mpr121Class::setPadThresholds(const uint8_t *values,bool recalibrate) {
  // Preserve electrode count and GPIO mode. CL=10 reloads baselines from the first sample.
  const uint8_t count=sequentialPins ? 9 : switchMask ? 11 : 12;
  const uint8_t stop=0, run=count | (recalibrate ? 0x80 : 0);
  uint8_t check[24];
  if (!writePadRegisters(ELE_CFG,&stop,1)) return false;
  const bool written=writePadRegisters(ELE0_T,values,count*2) &&
    readPadRegisters(ELE0_T,check,count*2) && !memcmp(values,check,count*2);
  const bool started=writePadRegisters(ELE_CFG,&run,1);
  return written && started;
}
#endif
