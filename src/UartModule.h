#ifndef UARTMODULE_H
#define UARTMODULE_H
#include <Arduino.h>

void serialCheck(void* param);
void sendCommand(byte* command);

#endif