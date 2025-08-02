#include <UartModule.h>
#include <Arduino.h>
#include <TinyGPSPlus.h>

const portTickType xTicksToWait = 1000 / portTICK_RATE_MS;

typedef struct{
    TinyGPSPlus* _gps;
    int _gpsDelay;
    QueueHandle_t* queue_;
    // char* savePlaceholder;
    String moduleName_;
}TaskArgs;

void setMesureRate(byte* command){
    sendCommand(command);
}

String getData(TinyGPSPlus* gps, String moduleName){
  String data =  "GPS Module: " + moduleName + '\n' +
  "Sattelite: " + gps->getSattelite() + '\n' + 
  "Latitude: " + String(gps->location.lat(), 6) + '\n' + 
  "Longitude: " + String(gps->location.lng(), 6) + '\n' + 
  "Date: " + gps->date.day() +'.'+ gps->date.month() +'.'+ gps->date.year() +'.'+ '\n'+
  "Time: " + gps->time.hour() +':'+gps->time.minute() +':'+ gps->time.second() +'.'+gps->time.centisecond()+'\n'+
  "Visible sattelites info:\n" +
  "GPS: " + String(gps->stat.gpSatNum)+ '\n' +
  "GLONASS: " + String(gps->stat.glSatNum)+ '\n' +
  "GALILEO: " + String(gps->stat.gaSatNum)+ '\n' +
  "BEIDOU: " + String(gps->stat.bdSatNum)+ '\n' +
  "QZSS: " + String(gps->stat.gqSatNum)+ '\n' +
  "GNSS: " + String(gps->stat.gnSatNum)+ '\n';
  return data;
}

void gpsCheck(void* params) {
    TaskArgs* args = (TaskArgs*) params;
    TinyGPSPlus* gps = args->_gps;
    int gpsDelay = args->_gpsDelay;
    QueueHandle_t* queue = args->queue_;
    String moduleName = args->moduleName_;

    for (;;) {
        while (Serial2.available() > 0) {
            char c = Serial2.read();
            if (gps->encode(c)) {
                String GPSdata = getData(gps, moduleName);
                char* data = (char*) malloc(500);
                if (data != nullptr) {
                    strncpy(data, GPSdata.c_str(), 499);
                    data[499] = '\0';

                    if (xQueueSend(*queue, data, 0) == pdTRUE) {
                        Serial.println("Success added to queue");
                    } else {
                        Serial.println("Queue full, discarding");
                        free(data);
                    }
                }
            }
        }
        vTaskDelay(gpsDelay / portTICK_PERIOD_MS);
    }
}
void enableSattelits(byte* command){
    sendCommand(command);
}