#ifndef MOTOR_H
#define MOTOR_H

#include "common.h"
#include "motor_if.h" /* MW 내부 구현이므로 interface 참조 가능 */

/*
 * MW Layer 내부 구현 헤더
 * Application Layer에서 직접 include 금지!
 * motor_if.h를 통해서만 접근!
 */

/* A4988 내부 구조체 [1] */
typedef struct
{
  uint8_t step_pin;
  uint8_t dir_pin;
  uint8_t enable_pin;
  uint8_t sleep_pin;
  uint8_t reset_pin;
  uint8_t fault_pin;
  MotorIf_State_e state;
  uint32_t step_start_time; /* 스텝 시작 시간 (타임아웃 감지용) */
} Motor_t;

#endif