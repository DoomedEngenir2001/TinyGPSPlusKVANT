#include <Arduino.h>
#include "UserHTTPClient.h"
#define SERIAL_TIME 2000
const char* api= "http://192.168.1.34:8000/gps_data"; // fix it
void serialCheck(void* param){
  for(;;){
    while (Serial2.available() > 0){
      Serial.println("-------------------");
      String data = Serial2.readStringUntil('\n');
      Serial.println(data);
      Serial.println("-------------------");
      vTaskDelay(SERIAL_TIME / portTICK_PERIOD_MS);
    }
  }
}
void serialCheckSendHTTP(void* param){
  // String* api = (String*) param;
    for(;;){
    while (Serial2.available() > 0){
      const char* data = Serial2.readStringUntil('\n').c_str();
      // Serial.println(data);
      bool status = transferString(api, data);
      if (status)Serial.println("succesfully sended");
      else Serial.println("failde to send");
      vTaskDelay(SERIAL_TIME / portTICK_PERIOD_MS);
    }
  }
}
void sendCommand(byte* command){
    int len = sizeof(command);
    Serial2.write(command, len);
}