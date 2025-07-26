#include <TinyGPSPlus.h>
#include "ubx.h"

#define UART_SPEED 9600
#define GPS_TIME 3000
// Создаем объект GPS
// TaskArgs args;
  TinyGPSPlus gps = TinyGPSPlus();
  // enable_glonass();
  TaskArgs args = {
    ._gps = &gps,
    ._gpsDelay = GPS_TIME
  };

void setup() {
  Serial.begin(UART_SPEED);
  Serial2.begin(UART_SPEED);
  // esp_gdbstub_init();
  delay(1000);
  setMeasureRateUBX(5000);

xTaskCreate(gpsCheck, "gps_check", 2048, (void*) &args, 1, NULL);
//  xTaskCreate(serialCheck, "serial_check", 2048, NULL, 1, NULL);
}
void loop() {}



