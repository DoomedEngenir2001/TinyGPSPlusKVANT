#include <TinyGPSPlus.h>
#include "ubx.h"

#define UART_SPEED 9600

// Создаем объект GPS
TinyGPSPlus gps;
void setup() {
  Serial.begin(UART_SPEED);
  Serial2.begin(UART_SPEED);
  delay(1000);
  setMeasureRate(GPS_TIME);
  enable_glonass();
  //xTaskCreate(gps_check_ubx, "gps_check_ubx", 2048, (void*) &gps, 1, NULL);
   xTaskCreate(serial_check, "serial_check", 2048, NULL, 1, NULL);
}
void loop() {}



