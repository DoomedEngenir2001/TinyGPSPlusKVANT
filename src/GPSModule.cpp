#include <GPSModule.h>

GPSModule::GPSModule(TinyGPSPlus* _gps, GPSModule_t type): gps(_gps), module(type){}

bool GPSModule::waitForAckUBX(byte clsID, byte msgID, int timeout){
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

void GPSModule::calcChecksum(byte *data, int length, byte &CK_A, byte &CK_B){
    CK_A = 0;
    CK_B = 0;

    for (int i = 0; i < length; i++) {
        CK_A += data[i];
        CK_B += CK_A;
    }
}

bool GPSModule::setMeasureRateTAU(int periodMs){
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

   command[6] = (byte) periodMs & 0xFF;
   command[7] = (byte) (periodMs >> 8) & 0xFF;

  int payloadLen = command[4] | (command[5] << 8);
  int checksumLen = 4 + payloadLen; 

  uint8_t CK_A, CK_B;
  calcChecksum(&command[2], checksumLen, CK_A, CK_B);

  int cmdSize = sizeof(command);
  command[cmdSize - 2] = CK_A;
  command[cmdSize - 1] = CK_B;
  for(int i=0; i< sizeof(command); i++)Serial2.write(command[i]);
  return true;
}


bool GPSModule::setMeasureRateUBX(int periodMs){
    byte hexPeriod[2];
    hexPeriod[0] = periodMs & 0xFF;
    hexPeriod[1] = (periodMs >> 8 ) & 0xFF;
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
    calcChecksum(&setPeriodCommand[2], 10, CK_A, CK_B);
    setPeriodCommand[12] = CK_A;
    setPeriodCommand[13] = CK_B;
    for(int i=0; i< 14; i++)Serial2.write(setPeriodCommand[i]);
    delay(500);
    bool flag = waitForAckUBX(0x06, 0x08, 1000);
    return flag;
}

bool GPSModule::encode(char c){
    return gps->encode(c);
}

String GPSModule::getData(){
  String moduleName;
  if (module == UBX) {
    moduleName = "UBX";
  } else if (module == TAU){
    moduleName = "TAU";
  }
  String data =  "GPS Module: " + moduleName + '\n' +
  "Sattelite: " + gps->getSattelite() + '\n' + 
  "Latitude: " + String(gps->location.lat(), 6) + '\n' + 
  "Longitude: " + String(gps->location.lng(), 6) + '\n' + 
  "Date: " + gps->date.day() +'.'+ gps->date.month() +'.'+ gps->date.year() +'.'+ '\n'+
  "Time: " + gps->time.hour() +':'+gps->time.minute() +':'+ gps->time.second() +'.'+gps->time.centisecond()+'\n' +
  "Visible sattelites info:\n" +
  "GPS: " + String(gps->stat.gpSatNum)+ '\n' +
  "GLONASS: " + String(gps->stat.glSatNum)+ '\n' +
  "GALILEO: " + String(gps->stat.gaSatNum)+ '\n' +
  "BEIDOU: " + String(gps->stat.bdSatNum)+ '\n' +
  "QZSS: " + String(gps->stat.gqSatNum)+ '\n' +
  "GNSS: " + String(gps->stat.gnSatNum)+ '\n';
  return data;
}