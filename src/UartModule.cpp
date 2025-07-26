#include <Arduino.h>
#define SERIAL_TIME 2000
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

void sendCommand(byte* command){
    int len = sizeof(command);
    Serial2.write(command, len);
}