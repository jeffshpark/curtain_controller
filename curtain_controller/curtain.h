#ifndef CURTAIN_H
#define CURTAIN_H

/*
 * Application Layer
 * MW 접근은 motor_if.h 통해서만!
 */
#include "common.h"
#include "motor_if.h"  /* MW Interface만 참조 */

/* 커튼 상태 */
typedef enum {
  CURTAIN_STATE_CLOSED = 0,
  CURTAIN_STATE_OPEN   = 1
} Curtain_State_e;

/* 커튼 구조체 */
typedef struct {
  Curtain_State_e state;
  uint32_t        total_steps;
  uint32_t        speed_us;
} Curtain_t;

Ret_e           Curtain_Init    (Curtain_t* curtain,
                                 uint32_t total_steps,
                                 uint32_t speed_us);
Ret_e           Curtain_Open   (Curtain_t* curtain);
Ret_e           Curtain_Close  (Curtain_t* curtain);
Curtain_State_e Curtain_GetState(const Curtain_t* curtain);

#endif