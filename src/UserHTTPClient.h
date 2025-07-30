#ifndef USERHTTPCLIENT_H
#define USERHTTPCLIENT_H

#include "WiFi.h"
#include "HTTPClient.h"

bool WiFiConnect(const char* ssid, const char* pwd); // connect wifi 
bool transferString(const char* api, const char* data);
#endif