#ifndef BLYNK_HANDLER_H
#define BLYNK_HANDLER_H

#include "common.h"

/* 전방 선언 */
struct Curtain_s;
typedef struct Curtain_s Curtain_t;

/*
 * Application Layer
 * power_manager와 상호참조 가능
 * curtain을 통해 MW 간접 접근
 */

Ret_e Blynk_Init(const char *auth,
                 Curtain_t *curtain);
void Blynk_Run(void);
void Blynk_ResetControlPins(void);
void Blynk_NotifyError(void);
void Blynk_NotifyNormal(void);
bool_t Blynk_IsConnected(void);
void Blynk_Log(const char *message);

#endif