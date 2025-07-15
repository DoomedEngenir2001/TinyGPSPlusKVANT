#include <Arduino.h>
#include <TinyGPSPlus.h>
#define GPS_TIME 10000

void calcUBXChecksum(byte *data, int length, byte &CK_A, byte &CK_B) {
  CK_A = 0;
  CK_B = 0;

  for (int i = 0; i < length; i++) {
    CK_A += data[i];
    CK_B += CK_A;
  }
}
void setMeasureRate(int periodMs){
    byte hexPeriod[2];
    hexPeriod[0] = periodMs & 0xFF;
    hexPeriod[1] = (periodMs >> 8 ) & 0xFF;
    Serial.print(hexPeriod[0] + " " + hexPeriod[1]);
    byte setPeriodCommand[] = {
        0xB5, 0x62, // ubx header
        0x06, 0x08, // Message class + ID (CFG-RATE)
        0x06, 0x00, // payload length
        hexPeriod[0], hexPeriod[1], // measurement period
        0x01, 0x00, // navRate
        0x01, 0x00, // timeRef
        0x00, 0x00, // checksum
    };
    byte CK_A, CK_B;
    calcUBXChecksum(&setPeriodCommand[2], 10, CK_A, CK_B);
    // Insert checksum into message
    setPeriodCommand[12] = CK_A;
    setPeriodCommand[13] = CK_B;
    // set to module
    Serial.print("Setting measure rate");
    for (int i =0; i< 14; i++)Serial2.write(setPeriodCommand[i]);
    Serial.print("Measure rate set: " + periodMs);
}

void gps_check_ubx(void* param){
  TinyGPSPlus* gps_ = (TinyGPSPlus*) param;
  for (;;){
  while (Serial2.available() > 0) {
    if (gps_->encode(Serial2.read())) {
      // Если есть данные
      if (gps_->location.isValid() && gps_->date.isValid() && gps_->time.isValid() && gps_->speed.isValid()) {
        // Выводим координаты
        Serial.print("Latitude: ");
        Serial.print(gps_->location.lat(), 6);
        Serial.print(" Longitude: ");
        Serial.println(gps_->location.lng(), 6);
        // Выводим время
        Serial.print("Time: ");
        Serial.print(gps_->time.hour());
        Serial.print(":");
        Serial.print(gps_->time.minute());
        Serial.print(":");
        Serial.println(gps_->time.second());
        // Выводим скорость
        vTaskDelay(GPS_TIME / portTICK_PERIOD_MS);
      }
    }
  }
}
}


void serial_check(void* param){
  for(;;){
    while (Serial2.available() > 0){
      Serial.println("-------------------");
      String data = Serial2.readStringUntil('\n');
      Serial.println(data);
      Serial.println("-------------------");
      vTaskDelay(500 / portTICK_PERIOD_MS);
    }
  }
}