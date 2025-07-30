#include <TinyGPSPlus.h>
#include "ubx.h"
#include "UserHTTPClient.h"

#define UART_SPEED_GPS 9600
#define UART_SPEED_MONITOR 115200
#define GPS_TIME 3000

TinyGPSPlus gps = TinyGPSPlus();
TaskArgs args = {
    ._gps = &gps,
    ._gpsDelay = GPS_TIME
};

const char* ssid = "ZyXEL_KEENETIC_4G_503B28";
const char* password = "xuyegoznaet";
//void* arg = (void*) &api;
void setup() {
  setCpuFrequencyMhz(160);
  Serial.begin(UART_SPEED_MONITOR);
  Serial2.begin(UART_SPEED_GPS);
  delay(1000);
  setMeasureRateUBX(2000);
  bool status = WiFiConnect(ssid, password);
  if (status){
    Serial.println("wifi connected");
    xTaskCreate(serialCheckSendHTTP, "gps_check_send_http", 8192, NULL, 1, NULL);
  } 
  else Serial.println("failed connect");

// xTaskCreate(gpsCheck, "gps_check", 2048, (void*) &args, 1, NULL);
//  xTaskCreate(serialCheck, "serial_check", 2048, NULL, 1, NULL);
}
void loop() {}



