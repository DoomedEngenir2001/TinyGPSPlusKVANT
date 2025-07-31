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

String getData(TinyGPSPlus* gps){
  String data =  "Sattelite: " + gps->getSattelite() + '\n' + 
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

void gpsCheck(void* params){
  TaskArgs* args = (TaskArgs*) params;
  TinyGPSPlus* gps = args->_gps;
  int gpsDelay = args->_gpsDelay;
  for (;;){
  while (Serial2.available() > 0) {
    char c =Serial2.read();
    if(gps->encode(c)){
      Serial.println(getData(gps));
    }
  }
    vTaskDelay(gpsDelay / portTICK_PERIOD_MS);
  }
}
void enableSattelits(byte* command){
    sendCommand(command);
}