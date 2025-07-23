#include <TinyGPSPlus.h>
#include "ubx.h"

#define UART_SPEED 9600
#define GPS_TIME 5000
// Создаем объект GPS
TinyGPSPlus gps;
void setup() {
  Serial.begin(UART_SPEED);
  Serial2.begin(UART_SPEED);
  delay(1000);
  setMeasureRateUBX(5000);
  // enable_glonass();
  //xTaskCreate(gps_check_ubx, "gps_check_ubx", 2048, (void*) &gps, 1, NULL);
  // static TaskArgs args = {
  //   ._gps= &gps,
  //   ._gpsDelay = GPS_TIME
  // };
   xTaskCreate(serialCheck, "serial_check", 2048, NULL, 1, NULL);
}
void loop() {}



