#include "WiFi.h"
#include "HTTPClient.h"
#include "Arduino.h"
#define WiFi_TRIES 10
#define PORT 80

bool WiFiConnect(const char* ssid, const char* pwd){ // connect wifi 
    u_int8_t tries= WiFi_TRIES;
    WiFi.begin(ssid, pwd);
    while (--tries && WiFi.status() != WL_CONNECTED){
        delay(500);
        Serial.println("IP: " +  WiFi.localIP());
    }
    if (WiFi.status() != WL_CONNECTED)return false;
    else return true;
} 
bool transferString(const char* api, String* data_){
    HTTPClient http;
    http.begin(api);
    http.addHeader("Content-Type", "application/json");
    String reqData = "{\"data\":\"" + *data_ + "\"" + "}";
    Serial.print(reqData);
    int responseCode = http.POST(reqData);
    http.end();
    Serial.println(responseCode);
    if(responseCode == HTTP_CODE_OK)return true;
    else return false;
}