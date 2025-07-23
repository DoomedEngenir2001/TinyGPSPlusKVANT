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

void gpsCheck(void* params){
  TaskArgs* args = (TaskArgs*) params;
  TinyGPSPlus* gps = args->_gps;
  int gpsDelay = args->_gpsDelay;
  for (;;){
  while (Serial2.available() > 0) {
    if (gps->encode(Serial2.read())) {
      // Если есть данные
      if (gps->location.isValid() && gps->date.isValid() && gps->time.isValid() && gps->speed.isValid()) {
        // Выводим координаты
        Serial.print("Latitude: ");
        Serial.print(gps->location.lat(), 6);
        Serial.print(" Longitude: ");
        Serial.println(gps->location.lng(), 6);
        // Выводим время
        Serial.print("Time: ");
        Serial.print(gps->time.hour());
        Serial.print(":");
        Serial.print(gps->time.minute());
        Serial.print(":");
        Serial.println(gps->time.second());
        // Выводим скорость
        vTaskDelay(gpsDelay / portTICK_PERIOD_MS);
        }
    }
}}}
void enableSattelits(byte* command){
    sendCommand(command);
}