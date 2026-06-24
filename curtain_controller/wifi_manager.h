#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H

#include "common.h"
#include <WiFi.h>

/*
 * Application Layer
 * curtain과 상호참조 가능
 */

Ret_e WiFi_Init      (const char* ssid,
                      const char* password);
bool_t WiFi_IsConnected(void);
Ret_e WiFi_Reconnect  (void);

#endif