#include <TinyGPSPlus.h>
#include "ubx.h"

#define UART_SPEED_GPS 9600
#define UART_SPEED_MONITOR 115200
#define GPS_TIME 3000

TinyGPSPlus gps = TinyGPSPlus();
TaskArgs args = {
    ._gps = &gps,
    ._gpsDelay = GPS_TIME
};

void setup() {
  Serial.begin(UART_SPEED_MONITOR);
  Serial2.begin(UART_SPEED_GPS);
  delay(1000);
  setMeasureRateUBX(5000);

xTaskCreate(gpsCheck, "gps_check", 2048, (void*) &args, 1, NULL);
//  xTaskCreate(serialCheck, "serial_check", 2048, NULL, 1, NULL);
}
void loop() {}



