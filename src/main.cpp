#include "ubx.h"
#include "UserHTTPClient.h"

#define UART_SPEED_GPS 9600
#define UART_SPEED_MONITOR 115200
#define GPS_TIME 10000
#define GPS_MODULE "UBX_NEO_8M"
const char* ssid = "ZyXEL_KEENETIC_4G_503B28";
const char* password = "xuyegoznaet";
char buffer[512];
TinyGPSPlus gps = TinyGPSPlus();
SemaphoreHandle_t mutex = xSemaphoreCreateMutex();
QueueHandle_t queue = xQueueCreate(5,sizeof(char*) );

// char* GPSdata = new char[256];
TaskArgs argsGPS = {
    ._gps = &gps,
    ._gpsDelay = GPS_TIME,
    .moduleName_ = GPS_MODULE,
};

TaskArgsWiFi argsWiFiClient{
    ._gps = &gps,
    ._gpsDelay = GPS_TIME,
    .moduleName_ = GPS_MODULE,
    .mutex_ = mutex,
};

TaskArgsServer argsServer = {
    ._gps = &gps,
    .module_name = GPS_MODULE,
    .mutex = mutex
};


//void* arg = (void*) &api;
void setup() {
  setCpuFrequencyMhz(160);
  Serial.begin(UART_SPEED_MONITOR);
  Serial2.begin(UART_SPEED_GPS);
  delay(1000);
  setMeasureRateUBX(2000);
  bool status = WiFiConnect(ssid, password);
  if (status && queue != NULL){
    Serial.println("wifi connected");
    xTaskCreate(server_run, "gps_server", 8192, &argsServer, 1, NULL);
   // xTaskCreate(gpsCheck, "gps_check", 4096,  &argsGPS, 1, NULL);
   xTaskCreate(gpsCheckClient, "gps_check", 4096,  &argsWiFiClient, 1, NULL);
  } 
  else Serial.println("failed connect");


//  xTaskCreate(serialCheck, "serial_check", 2048, NULL, 1, NULL);
}
void loop() {}



