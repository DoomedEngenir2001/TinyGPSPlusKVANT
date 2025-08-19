#include "WiFi.h"
#include "HTTPClient.h"
#include "Arduino.h"
#include <WebServer.h>
#include "TinyGPSPlus.h"
#include <GPSModule.h>

#define WiFi_TRIES 10
#define PORT 80
#define SERVER_DELAY 5000

typedef struct{
    TinyGPSPlus* _gps;
    String module_name;
    SemaphoreHandle_t mutex;
    char* buffer;
} TaskArgsServer;

const portTickType xTicksToWait = 1000 / portTICK_RATE_MS;
WebServer server(80);
char index_html[2000];
const char* index_html_tpl=R"rawliteral(
<!DOCTYPE html>
<html lang="ru">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>ESP32 Web Interface</title>
  <style>
    body {
      font-family: Arial, sans-serif;
      text-align: center;
      font-size: 20px;
      background-color: #f4f4f4;
      margin: 0;
      padding: 0;
    }
    header {
      background-color: #007ACC;
      color: white;
      padding: 1em 0;
    }
    main {
      padding: 2em;
      display: flex;
      flex-direction: column;
    }
  </style>
  <script>setTimeout(()=>{window.location.reload()}, 1000);</script>
</head>
<body>
  <header>
    <h1>ESP32 GPS Dashboard</h1>
  </header>
    <main>
    %s 
    </main>
</body>
</html>
)rawliteral";

bool WiFiConnect(const char* ssid, const char* pwd){ // connect wifi 
    u_int8_t tries= WiFi_TRIES;
    WiFi.begin(ssid, pwd);
    while (--tries && WiFi.status() != WL_CONNECTED){
        delay(500);
        Serial.println("IP: " +  WiFi.localIP().toString());
    }
    if (WiFi.status() != WL_CONNECTED)return false;
    else return true;
} 

void dashboardHandler(){
    server.send(200, "text/html", index_html);
}

void server_run(void* params){
    server.on("/",dashboardHandler);
    server.begin();
    Serial.println("Server runned");
    for(;;){
        TaskArgsServer* args = (TaskArgsServer*) params;
        SemaphoreHandle_t mutex= args->mutex;
        xSemaphoreTake(mutex, portMAX_DELAY);
        TinyGPSPlus* gps = args->_gps;
        String moduleName = args->module_name;
        // String data = getHTMLData(args->_gps, args->module_name);
        // snprintf(index_html, sizeof(index_html), index_html_tpl, data.c_str());
        server.handleClient();
        xSemaphoreGive(mutex);
        vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
}

bool transferString(const char* api, String* data_){
    HTTPClient http;
    http.begin(api);
    http.addHeader("Content-Type", "application/json");
    int responseCode = http.POST(*data_);
    http.end();
    if(responseCode == HTTP_CODE_OK)return true;
    else return false;
}