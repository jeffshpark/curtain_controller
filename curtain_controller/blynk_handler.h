#ifndef BLYNK_HANDLER_H
#define BLYNK_HANDLER_H

#include "common.h"
#include "curtain.h"
#include "power_manager.h"  /* App 계층 상호참조 */

/*
 * Application Layer
 * power_manager와 상호참조 가능
 * curtain을 통해 MW 간접 접근
 */

Ret_e Blynk_Init(const char* auth,
                 Curtain_t* curtain);
void  Blynk_Run (void);

#endif