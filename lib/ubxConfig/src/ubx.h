#ifndef UBX_H
#define UBX_H
#define GPS_TIME 5000

#include <Arduino.h>
#include <TinyGPSPlus.h>
#include <GPSModule.h>
struct params{
  TinyGPSPlus gps_;
  int gps_delay_;
};
void setMeasureRateUBX(int periodMs);
void enableSattelitsUBX();
#endif