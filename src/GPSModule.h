#ifndef GPSMODULE_H
#define GPSMODULE_H
#include "UartModule.h"
#include <Arduino.h>
#include <TinyGPSPlus.h>
// #include <bluetooth.h>

// typedef struct{
//     TinyGPSPlus* _gps;
//     int _gpsDelay;
//     String moduleName_;
//     char* buffer;
// }TaskArgs;

// typedef struct{
//     TinyGPSPlus* _gps;
//     int _gpsDelay;
//     String moduleName_;
//     SemaphoreHandle_t mutex_;
// }TaskArgsWiFi;

// typedef  struct{
//     BLEServer* server;
//     BLEService* service; 
//     BLEAdvertising* adv;
//     BLECharacteristic* gpsBLEData;
//     TinyGPSPlus* _gps;
//     String moduleName_;
// }TaskArgsBLE;


String getData(TinyGPSPlus* gps, String moduleName);
void setMesureRate(byte* command);
void gpsCheck(void* params);
// void enableSattelits(byte* command);
// void gpsCheckClient(void* params);
// void gpsCheckBLE(void* params);
// String getHTMLData(TinyGPSPlus* gps, String moduleName);
String getJSONData(TinyGPSPlus* gps, String moduleName);

#endif