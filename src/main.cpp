#include <GPSModule.h>

#define UART_SPEED_GPS 115200
#define UART_SPEED_MONITOR 115200
#define GPS_TIME 3000

TinyGPSPlus gps = TinyGPSPlus();
GPSModule_t moduleName = UBX;

GPSModule gpsModule(&gps, moduleName);

typedef struct{
    GPSModule* _gps;
    int _gpsDelay;
}TaskArgs;

TaskArgs argsGPS = {
  ._gps = &gpsModule,
  ._gpsDelay = 3000
};

void gpsCheck(void* params) {
    TaskArgs* args = (TaskArgs*) params;
    GPSModule* gpsModule = args->_gps;
    int gpsDelay = args->_gpsDelay;
    for (;;) {
        while (Serial2.available() > 0) {
            char c = Serial2.read();
            if (gpsModule->encode(c)) {
                String GPSdata = gpsModule->getData();
                Serial.println(GPSdata);
            }
        }
        vTaskDelay(gpsDelay / portTICK_PERIOD_MS);
    }
}
void setup() {
  Serial.begin(UART_SPEED_MONITOR);
  Serial2.begin(UART_SPEED_GPS);
  delay(1000);
  gpsModule.setMeasureRateTAU(GPS_TIME);
  delay(1000);
   xTaskCreate(gpsCheck, "gps_check", 4096,  &argsGPS, 1, NULL);
}
void loop() {}



