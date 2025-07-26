#include <UartModule.h>
#include <Arduino.h>
#include <TinyGPSPlus.h>

typedef struct{
    TinyGPSPlus* _gps;
    int _gpsDelay;
}TaskArgs;

void setMesureRate(byte* command){
    sendCommand(command);
}

String getGNSSData(TinyGPSPlus* gps){
  String data =  "Sattelite: " + gps->getSattelite() + '\n' + 
  "Latitude: " + String(gps->location.lat(), 6) + '\n' + 
  "Longitude: " + String(gps->location.lng(), 6) + '\n' + 
  "Date: " + gps->date.day() +'.'+ gps->date.month() +'.'+ gps->date.year() +'.'+ '\n'+
  "Time: " + gps->time.hour() +':'+gps->time.minute() +':'+ gps->time.second() +'.'+gps->time.centisecond()+'\n';
  return data;
}

void gpsCheck(void* params){
  TaskArgs* args = (TaskArgs*) params;
  TinyGPSPlus* gps = args->_gps;
  int gpsDelay = args->_gpsDelay;
  for (;;){
  while (Serial2.available() > 0) {
    char c =Serial2.read();
    gps->encode(c);
    if(gps->location.isUpdated()){
      Serial.println(getGNSSData(gps));
    }
  }
    vTaskDelay(gpsDelay / portTICK_PERIOD_MS);
  }
}
void enableSattelits(byte* command){
    sendCommand(command);
}