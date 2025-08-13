#include <Arduino.h>
#include "GPSModule.h"


bool waitForAckTAU(byte clsID, byte msgID, int timeout = 1000){
    return true;
}
void calculateTAUChecksum(byte *data, int length, byte &CK_A, byte &CK_B){
  CK_A = 0;
  CK_B = 0;

  for (int i = 0; i < length; i++) {
    CK_A += data[i];
    CK_B += CK_A;
  }
} 
void setMeasureRateTAU(int periodMs){
  // базовый шаблон (как в твоём репо), последний 2 байта — контрольная сумма
  uint8_t command[] = {
    0xF1, 0xD9,
    0x06, 0x42,
    0x14, 0x00,
    0x00, 0x0A,
    0x38, 0x00,
    0x64, 0x00,
    0x00, 0x00,
    0x00, 0x00,
    0x00, 0x00,
    0x00, 0x00,
    0x00, 0x00,
    0x00, 0x00,
    0x00, 0x00,
    0x02, 0x24
  };

  // вставляем период (little-endian) туда, где у тебя сейчас 0x00,0x0A (индексы 6 и 7)
   command[6] = (byte) periodMs & 0xFF;
   command[7] = (byte) (periodMs >> 8) & 0xFF;

  // payloadLen берём из командных байт [4..5] (little-endian)
  int payloadLen = command[4] | (command[5] << 8);
  int checksumLen = 4 + payloadLen; // class(2) + len(2) + payload

  // вычисляем checksum по байтам начиная с index 2
  uint8_t CK_A, CK_B;
  calculateTAUChecksum(&command[2], checksumLen, CK_A, CK_B);

  // ставим вычисленные CK в конец пакета
  int cmdSize = sizeof(command);
  command[cmdSize - 2] = CK_A;
  command[cmdSize - 1] = CK_B;

  // печать пакета в hex для дебага
  Serial.print("Send: ");
  for (int i = 0; i < cmdSize; ++i) {
    if (command[i] < 0x10) Serial.print('0');
    Serial.print(command[i], HEX);
    Serial.print(' ');
  }
  // отправляем в модуль (Serial2 — как у тебя)
  // Serial2.write(command, cmdSize);
  // while (Serial2.available()){
  //   byte c = Serial2.read();
  //   if (c >= 0x00 && c <= 0x7F){
  //     Serial.print((char)c);
  //     Serial.print(' ');
  //   }else {
  //     Serial.print(c);
  //     Serial.print(' ');
  //   }

  // }
}

