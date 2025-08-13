#include "tau.h"
#include "UserHTTPClient.h"

#define UART_SPEED_GPS 115200
#define UART_SPEED_MONITOR 115200
#define GPS_TIME 1000
#define GPS_MODULE "TAU 1201"
const char* ssid = "ZyXEL_KEENETIC_4G_503B28";
const char* password = "xuyegoznaet";
// const char* ssid = "Uknown Net";
// const char* password = "xyiegoznaet";

// char buffer[512];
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
  // setCpuFrequencyMhz(80);
  Serial.begin(UART_SPEED_MONITOR);
  Serial2.begin(UART_SPEED_GPS);
  delay(1000);
  // setMeasureRateTAU(GPS_TIME);
  delay(1000);
  bool status = WiFiConnect(ssid, password);
  if (status && queue != NULL){
    Serial.println("wifi connected");
     xTaskCreate(server_run, "gps_server", 8192, &argsServer, 1, NULL);
  //  xTaskCreate(gpsCheck, "gps_check", 4096,  &argsGPS, 1, NULL);
    xTaskCreate(gpsCheckClient, "gps_check", 4096,  &argsWiFiClient, 1, NULL);
  } 
  else Serial.println("failed connectm");
  while (Serial2.available())
  {
    Serial.print(Serial2.readString());
  }
  

//   xTaskCreate(serialCheck, "serial_check", 2048, NULL, 1, NULL);
}
void loop() {}



