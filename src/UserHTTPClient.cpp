#include "WiFi.h"
#include "HTTPClient.h"
#include "Arduino.h"
#include <WebServer.h>
#include "TinyGPSPlus.h"

#define WiFi_TRIES 10
#define PORT 80
#define SERVER_DELAY 5000


typedef struct{
    TinyGPSPlus* _gps;
    String module_name;
    QueueHandle_t* queue_;
} TaskArgsServer;
const portTickType xTicksToWait = 1000 / portTICK_RATE_MS;
WebServer server(80);
char index_html[1500];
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
</head>
<body>
  <header>
    <h1>ESP32 GPS Dashboard</h1>
  </header>
    <main>
    <div> %s </div>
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
    
    TaskArgsServer* args = (TaskArgsServer*) params;
    TinyGPSPlus* gps = args->_gps;
    String moduleName = args->module_name;
    QueueHandle_t* queue= args->queue_;
    server.on("/", dashboardHandler);
    server.begin();
    Serial.print("Server runned");
    for(;;){
        char buffer[500];
        xQueueReceive(*queue, buffer, xTicksToWait);
        snprintf(index_html, sizeof(index_html), index_html_tpl, buffer);
        server.handleClient();
        vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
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