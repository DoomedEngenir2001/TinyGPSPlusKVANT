#include <Arduino.h>
#include <TinyGPSPlus.h>
#define GPS_TIME 5000

void showSattelitsInfo(byte* data, int len);

void calcUBXChecksum(byte *data, int length, byte &CK_A, byte &CK_B) {
  CK_A = 0;
  CK_B = 0;

  for (int i = 0; i < length; i++) {
    CK_A += data[i];
    CK_B += CK_A;
  }
}

bool waitForAck(byte clsID, byte msgID, int timeout = 1000) {
  unsigned long start = millis();
  while (millis() - start < timeout) {
    if (Serial2.available() >= 10) { // ACK packet is always 10 bytes
      if (Serial2.read() == 0xB5 && Serial2.read() == 0x62) {
        byte cls = Serial2.read();
        byte id = Serial2.read();
        byte lenL = Serial2.read();
        byte lenH = Serial2.read();
        byte ackCls = Serial2.read();
        byte ackID = Serial2.read();
        Serial2.read(); // CK_A
        Serial2.read(); // CK_B

        if (cls == 0x05) { // ACK class
          if (id == 0x01 && ackCls == clsID && ackID == msgID) {
            Serial.println("ACK received");
            return true;
          }
          if (id == 0x00 && ackCls == clsID && ackID == msgID) {
            Serial.println("NAK received");
            return false;
          }
        }
      }
    }
  }
  Serial.println("No ACK/NAK received (timeout)");
  return false;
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
    for (int i =0; i< 14; i++)Serial2.write(setPeriodCommand[i]);
    delay(500);
    Serial.println("\nMeasure rate set: " + periodMs);
    bool flag = waitForAck(0x06, 0x08);
    if (flag)Serial.println("Setting up measure rate complete");
    else Serial.println("Setting up measure rate ruined");
    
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
      vTaskDelay(2000 / portTICK_PERIOD_MS);
    }
  }
}

void enable_glonass(){
    byte setGNSS[] = {
    0xB5, 0x62, 0x06, 0x3E, 0x24, 0x00,
    0x00, 0x02, 0x00,
    0x02,             // 2 системы: GPS + GLONASS
    0x00, 0x08, 0x08, 0x01, // GPS: id=0, 8 каналов, включено
    0x06, 0x08, 0x08, 0x01, // GLONASS: id=6, 8 каналов, включено
    // Остальные байты 0x00 для заполнения до 0x24 (36 байт payload)
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0xAA, 0xB0  // Checksum (предварительно рассчитан)
    };
    byte saveCFG[] = {
    0xB5, 0x62, 0x06, 0x09, 0x0D, 0x00,
    0x00, 0x00, 0x00, 0x00,   // clear mask
    0xFF, 0xFF, 0x00, 0x00,   // save mask (всё)
    0x00, 0x00, 0x00, 0x00,   // load mask
    0x01,                     // device mask: BBR+Flash
    0x17, 0x31                // Checksum (предварительно рассчитан)
    };
    int saveCommandLen = sizeof(saveCFG);
    int GLCommandLen = sizeof(setGNSS);
    Serial2.write(setGNSS, GLCommandLen);
    bool flag = waitForAck(0x06, 0x3E);
    if (flag)Serial.println("Setting up glonass complete");
    else Serial.println("Setting up glonass ruined");
    Serial2.write(saveCFG, saveCommandLen);
    flag = waitForAck(0x06, 0x09);
    if (flag)Serial.println("Setting up to eeprom complete");
    else Serial.println("Setting up to eeprom ruined");
    delay(500);

}