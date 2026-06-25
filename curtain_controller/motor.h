#ifndef MOTOR_H
#define MOTOR_H

#include "motor_if.h"
#include "common.h"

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
  MotorIf_State_e state;
} Motor_t;

#endif