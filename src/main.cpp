#include "tau.h"
#include "UserHTTPClient.h"

#define UART_SPEED_GPS 115200
#define UART_SPEED_MONITOR 115200
#define GPS_TIME 3000
#define GPS_MODULE "TAU 1201"

TinyGPSPlus gps = TinyGPSPlus();
SemaphoreHandle_t mutex = xSemaphoreCreateMutex();
QueueHandle_t queue = xQueueCreate(5,sizeof(char*) );


TaskArgs argsGPS = {
    ._gps = &gps,
    ._gpsDelay = GPS_TIME,
    .moduleName_ = GPS_MODULE,
};

void setup() {
  Serial.begin(UART_SPEED_MONITOR);
  Serial2.begin(UART_SPEED_GPS);
  delay(1000);
  setMeasureRateTAU(GPS_TIME);
   xTaskCreate(gpsCheck, "gps_check", 4096,  &argsGPS, 1, NULL);
}
void loop() {}



