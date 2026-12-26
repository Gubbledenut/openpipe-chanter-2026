#pragma once
#include <WiFi.h>
#include <WebServer.h>
#include <WebSocketsServer.h>


// EEPROM 0..31 holds OpenPipe settings. USB is unconditional. Wireless modes are a bit mask.
static constexpr int radioSlot=32;
static constexpr int keyLength=12;
static constexpr uint8_t radioBLE=1, radioAP=2, radioAll=radioBLE | radioAP;
static uint8_t radioMode=radioAll, nextRadio=radioAll;
static char networkKey[keyLength+1]={};
static bool apReady=false;
static WebServer web(80);

static void loadRadio() {
  if (EEPROM.read(radioSlot)==0x58 && EEPROM.read(radioSlot+1)<=radioAll)
    radioMode=nextRadio=EEPROM.read(radioSlot+1);
  constexpr char alphabet[]="ABCDEFGHJKLMNPQRSTUVWXYZ23456789";
  bool valid=EEPROM.read(radioSlot+2)==0xA8;
  for(int i=0;i<keyLength;i++){
    char c=EEPROM.read(radioSlot+3+i);
    if(!c || !strchr(alphabet,c)) valid=false;
    networkKey[i]=c;
  }
  if (valid) return;
  for(int i=0;i<keyLength;i++){
    networkKey[i]=alphabet[rp2040.hwrand32() & 31];
    EEPROM.write(radioSlot+3+i,networkKey[i]);
  }
  EEPROM.write(radioSlot+2,0xA8);
  EEPROM.commit();
}

static bool saveRadio(uint8_t mode) {
  if(mode>radioAll) return false;
  EEPROM.write(radioSlot,0x58);
  EEPROM.write(radioSlot+1,mode);
  if(!EEPROM.commit()) return false;
  nextRadio=mode;
  return true;
}
