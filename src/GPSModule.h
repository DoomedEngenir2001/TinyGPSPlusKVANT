#ifndef GPSMODULE_H
#define GPSMODULE_H
#include <Arduino.h>
#include <TinyGPSPlus.h>

typedef enum{
    UBX,
    TAU
}GPSModule_t;

class GPSModule{
    private:
        TinyGPSPlus* gps; 
        GPSModule_t module;
        bool waitForAckUBX(byte clsID, byte msgID, int timeout);
        void calcChecksum(byte *data, int length, byte &CK_A, byte &CK_B);
    public:
        GPSModule(TinyGPSPlus* _gps, GPSModule_t type);
        bool setMeasureRateTAU(int periodMs);
        bool setMeasureRateUBX(int periodMs);
        bool encode(char c);
        String getData();
};
#endif