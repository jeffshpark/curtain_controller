#ifndef POWER_MANAGER_H
#define POWER_MANAGER_H

#include "common.h"
#include "motor_if.h" /* MW Interface만 참조 */
#include "esp_sleep.h"
#include "esp_wifi.h"
#include <WiFi.h>

/*
 * Application Layer
 * blynk_handler와 상호참조 가능
 */

Ret_e Power_LightSleep(void);
Ret_e Power_WakeUp(void);

#endif