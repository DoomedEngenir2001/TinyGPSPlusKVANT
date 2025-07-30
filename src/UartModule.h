#ifndef UARTMODULE_H
#define UARTMODULE_H
#include <Arduino.h>
#include "UserHTTPClient.h"

void serialCheck(void* param);
void sendCommand(byte* command);
void serialCheckSendHTTP(void* param);
#endif