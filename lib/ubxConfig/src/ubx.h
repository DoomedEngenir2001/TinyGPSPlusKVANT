#ifndef UBX_H
#define UBX_H
#define GPS_TIME 5000

#include <Arduino.h>
#include <TinyGPSPlus.h>
struct params{
  TinyGPSPlus gps_;
  int gps_delay_;
};

void setMeasureRate(int periodMs);
void calcUBXChecksum(byte *data, int length, byte &CK_A, byte &CK_B);
void gps_check_ubx(void* param);
void serial_check(void* param);
void enable_glonass();
// void checkSattelits();
// void showSattelitsInfo(byte *buffer, int len);
#endif