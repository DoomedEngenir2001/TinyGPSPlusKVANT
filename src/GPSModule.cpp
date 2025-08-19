#include <UartModule.h>
#include <Arduino.h>
#include <TinyGPSPlus.h>
#include "UserHTTPClient.h"
// #include <bluetooth.h>

#define GPS_SCAN_TIME 100 // нужно чаще проверять gps, чтобы не было ситуции, когда мы к нему обращаемся, а в сериале нихуя нет
const portTickType xTicksToWait = 1000 / portTICK_RATE_MS;
const char* api_ = "http://192.168.1.34:8000/gps_data";
// const char* api_ = "http://10.197.143.200:8000/gps_data"; // change
typedef struct{
    TinyGPSPlus* _gps;
    int _gpsDelay;
    String moduleName_;
}TaskArgs;

// typedef  struct{
//     BLEServer* server;
//     BLEService* service; 
//     BLEAdvertising* adv;
//     BLECharacteristic* gpsBLEData;
//     TinyGPSPlus* _gps;
//     String moduleName_;
//  }TaskArgsBLE;

typedef struct{
    TinyGPSPlus* _gps;
    int _gpsDelay;
    String moduleName_;
    SemaphoreHandle_t mutex_;
    char* buffer;
}TaskArgsWiFi;


void setMesureRate(byte* command){
    sendCommand(command);
}

String getData(TinyGPSPlus* gps, String moduleName){
  String data =  "GPS Module: " + moduleName + '\n' +
//   "Sattelite: " + gps->getSattelite() + '\n' + 
  "Latitude: " + String(gps->location.lat(), 6) + '\n' + 
  "Longitude: " + String(gps->location.lng(), 6) + '\n' + 
  "Date: " + gps->date.day() +'.'+ gps->date.month() +'.'+ gps->date.year() +'.'+ '\n'+
  "Time: " + gps->time.hour() +':'+gps->time.minute() +':'+ gps->time.second() +'.'+gps->time.centisecond()+'\n';//+
//   "Visible sattelites info:\n" +
//   "GPS: " + String(gps->stat.gpSatNum)+ '\n' +
//   "GLONASS: " + String(gps->stat.glSatNum)+ '\n' +
//   "GALILEO: " + String(gps->stat.gaSatNum)+ '\n' +
//   "BEIDOU: " + String(gps->stat.bdSatNum)+ '\n' +
//   "QZSS: " + String(gps->stat.gqSatNum)+ '\n' +
//   "GNSS: " + String(gps->stat.gnSatNum)+ '\n';
  return data;
}
// String getHTMLData(TinyGPSPlus* gps, String moduleName){
//   String data =  "<div>GPS Module: " + moduleName + "</div>" +
//   "<div>Sattelite: " + gps->getSattelite() + "</div>" + 
//   "<div>Latitude: " + String(gps->location.lat(), 6) + "</div>" + 
//   "<div>Longitude: " + String(gps->location.lng(), 6) + "</div>" + 
//   "<div>Date: " + gps->date.day() +'.'+ gps->date.month() +'.'+ gps->date.year() +'.'+ "</div>"+
//   "<div>Time: " + gps->time.hour() +':'+gps->time.minute() +':'+ gps->time.second() +'.'+gps->time.centisecond()+"</div>"+
//   "<div>Visible sattelites info:</div>" +
//   "<div>GPS: " + String(gps->stat.gpSatNum)+ "</div>" +
//   "<div>GLONASS: " + String(gps->stat.glSatNum)+ "</div>" +
//   "<div>GALILEO: " + String(gps->stat.gaSatNum)+ "</div>" +
//   "<div>BEIDOU: " + String(gps->stat.bdSatNum)+ "</div>" +
//   "<div>QZSS: " + String(gps->stat.gqSatNum)+ "</div>" +
//   "<div>GNSS: " + String(gps->stat.gnSatNum)+ "</div>";
//   return data;
// }
String getJSONData(TinyGPSPlus* gps, String moduleName){
  String data =  "{\"module\":";
  data = data + '\"' + moduleName + "\"," +
  "\"latitude\":" + '\"' + String(gps->location.lat(), 6) + "\"," + 
  "\"longitude\":" + '\"' + String(gps->location.lng(), 6) +"\"," + 
  "\"time\":" + '\"' + gps->time.hour() +':'+gps->time.minute() +':'+ gps->time.second() +'.'+gps->time.centisecond()+"\",";
  return data;
}
void gpsCheck(void* params) {
    TaskArgs* args = (TaskArgs*) params;
    TinyGPSPlus* gps = args->_gps;
    int gpsDelay = args->_gpsDelay;
    String moduleName = args->moduleName_;
    for (;;) {
        while (Serial2.available() > 0) {
            char c = Serial2.read();
            if (gps->encode(c)) {
                String GPSdata = getData(gps, moduleName);
                Serial.println(GPSdata);
            }
        }
        vTaskDelay(gpsDelay / portTICK_PERIOD_MS);
    }
}

void gpsCheckClient(void* params){
    for (;;) {
        TaskArgsWiFi* args = (TaskArgsWiFi*) params;
        SemaphoreHandle_t mutex = args->mutex_;
        xSemaphoreTake(mutex, portMAX_DELAY);
        TinyGPSPlus* gps = args->_gps;
        int gpsDelay = args->_gpsDelay;
        String moduleName = args->moduleName_;
        while (Serial2.available() > 0) {
            char c = Serial2.read();
            if (gps->encode(c)) {
                  String GPSdata = getJSONData(gps, moduleName);
                  Serial.print(GPSdata);
                  transferString(api_, &GPSdata);
            }
        }
        xSemaphoreGive(mutex);
        vTaskDelay(GPS_SCAN_TIME / portTICK_PERIOD_MS);
    }
}
// void gpsCheckBLE(void* params){
//         for (;;) {
//         TaskArgsBLE* args = (TaskArgsBLE*) params;
//         BLEServer* server = args->server;
//         BLEService* service = args->service;
//         BLEAdvertising* adv = args->adv;
//         BLECharacteristic* gpsBLEData = args->gpsBLEData;
//         String module = args->moduleName_;
//         TinyGPSPlus* gps = args->_gps;
//             while (Serial2.available() > 0) {
//             char c = Serial2.read();
//             if (gps->encode(c)) {
//                   String GPSdata = getJSONData(gps, "TAU 1201");
//                   Serial.print(GPSdata);
//                   gpsBLEData->setValue(GPSdata.c_str());
//                   gpsBLEData->notify();
//             }
//         }
//         vTaskDelay(GPS_SCAN_TIME / portTICK_PERIOD_MS);
//     }

// }
void enableSattelits(byte* command){
    sendCommand(command);
}

