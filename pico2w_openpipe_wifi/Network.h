#pragma once
#include "WebAssets.h"
static WebSocketsServer socketServer(81);
static bool snapshot=true;

// Command 18 reads (127) or saves (0..3) startup radios. Never expose the key
// to a wireless client. Leave firmware update and recorder commands unavailable.
static size_t handleRequest(const uint8_t *data,size_t len,uint8_t *out,bool usb,bool wifi){
  if((len!=10 && len!=13) || memcmp(data,OpenPipeConfig::PREFIX,6) || data[len-1]!=247 ||
     (len==13 && data[6]!=OpenPipeConfig::BREATH_RANGE_APPLY && data[6]!=OpenPipeConfig::BREATH_RANGE_SAVE) ||
     data[7]>127 || data[8]>127 || data[6]==OpenPipeConfig::ENTER_UPDATE)return 0;
  if(data[6]==18){
    uint8_t result=0;
    if(data[8]!=127){
      if(!usb && !wifi) result=1;
      else if(playingNote!=255 && (usingBreath || FINGERING_USES_ON_SENSOR[presetId])) result=2;
      else if(!saveRadio(data[8])) result=1;
    }
    memcpy(out,data,8);
    out[6]=82; out[8]=result; out[9]=radioMode; out[10]=nextRadio;
    out[11]=apReady; out[12]=usb?1:wifi?2:0;
    if(usb) memcpy(out+13,networkKey,12);
    const size_t end=usb?25:13;
    out[end]=247;
    return end+1;
  }
  size_t n=0;
  OpenPipeConfig::processBleSysEx(data,len,out,OpenPipeConfig::MAX_FRAME,n);
  return n;
}

static void startNetwork(){
  IPAddress ip(192,168,4,1);
  WiFi.mode(WIFI_AP);
  if(!WiFi.softAPConfig(ip,ip,IPAddress(255,255,255,0)) ||
     !WiFi.softAP("OpenPipe Pico 2W",networkKey))return;
  web.onNotFound([]{
    String path=web.uri();
    if(path=="/") path="/index.html";
    for(const auto &a : assets) if(path==a.path){
      web.sendHeader("Content-Encoding","gzip");
      web.sendHeader("Cache-Control","no-store");
      web.send_P(200,a.mime,(const char*)a.data,a.length);
      return;
    }
    web.send(404,"text/plain","Not found");
  });
  web.begin();
  static const char *headers[]={"Origin"};
  socketServer.onValidateHttpHeader([](String name,String value){
    return !name.equalsIgnoreCase("Origin") || value=="http://192.168.4.1";
  },headers,1);
  socketServer.onEvent([](uint8_t client,WStype_t type,uint8_t *data,size_t len){
    if(type==WStype_CONNECTED) snapshot=true;
    if(type!=WStype_BIN)return;
    uint8_t reply[OpenPipeConfig::MAX_FRAME];
    size_t n=handleRequest(data,len,reply,false,true);
    if(n)socketServer.sendBIN(client,reply,n);
  });
  socketServer.begin();
  socketServer.enableHeartbeat(5000,2000,2);
  apReady=true;
}
static void serviceNetwork(){
  socketServer.loop();
  if(socketServer.connectedClients()){
    static uint8_t last[4]={};
    static uint32_t stamp=0;
    uint8_t frame[]={playingNote,cc2,uint8_t(sensorOK),uint8_t(usingBreath && breath.ready() && !breath.valid())};
    if(snapshot || memcmp(last,frame,4) || millis()-stamp>=200){
      socketServer.broadcastBIN(frame,4);
      memcpy(last,frame,4);
      stamp=millis();snapshot=false;
    }
  }
  web.handleClient();
}
