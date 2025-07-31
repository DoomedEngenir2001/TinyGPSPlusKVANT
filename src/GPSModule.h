#ifndef GPSMODULE_H
#define GPSMODULE_H
#include "UartModule.h"
#include <Arduino.h>
#include <TinyGPSPlus.h>

typedef struct{
    TinyGPSPlus* _gps;
    int _gpsDelay;
}TaskArgs;
String getData(TinyGPSPlus* gps);
void setMesureRate(byte* command);
void gpsCheck(void* params);
void enableSattelits(byte* command);
#endif