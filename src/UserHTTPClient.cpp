#include "WiFi.h"
#include "HTTPClient.h"
#include "Arduino.h"
#define WiFi_TRIES 10

bool WiFiConnect(const char* ssid, const char* pwd){ // connect wifi 
    u_int8_t tries= WiFi_TRIES;
    WiFi.begin(ssid, pwd);
    while (--tries && WiFi.status() != WL_CONNECTED){
        delay(500);
    }
    if (WiFi.status() != WL_CONNECTED)return false;
    else return true;
} 
bool transferString(const char* api, const char* data_){
    HTTPClient http;
    http.begin(api);
    http.addHeader("Content-Type", "text/plain");
    Serial.print(data_);
    int responseCode = http.POST(data_);
    http.end();
    Serial.println(responseCode);
    if(responseCode == HTTP_CODE_OK)return true;
    else return false;
}