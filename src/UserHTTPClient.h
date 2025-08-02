#ifndef USERHTTPCLIENT_H
#define USERHTTPCLIENT_H

#include "WiFi.h"
#include "HTTPClient.h"
#include "TinyGPSPlus.h"

typedef struct{
    TinyGPSPlus* _gps;
    String module_name;
    SemaphoreHandle_t mutex;
} TaskArgsServer;

bool WiFiConnect(const char* ssid, const char* pwd); // connect wifi 
void server_run(void* params);
bool transferString(const char* api, String* data);
#endif