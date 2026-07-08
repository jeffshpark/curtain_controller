#ifndef POWER_MANAGER_H
#define POWER_MANAGER_H

#include "common.h"

/*
 * Application Layer
 * blynk_handler와 상호참조 가능
 */

Ret_e Power_LightSleep(void);
Ret_e Power_WakeUp(void);

#endif