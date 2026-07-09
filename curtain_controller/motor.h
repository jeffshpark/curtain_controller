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
  MotorIf_State_e state;

  /* 스텝 진행 상태 (태스크 스케줄러용) */
  uint32_t current_step;    /* 현재 진행된 스텝 수 */
  uint32_t target_steps;    /* 목표 스텝 수 */
  MotorIf_Dir_e direction;  /* 이동 방향 */
  uint32_t speed_us;        /* 스텝 속도 (us) */
  uint32_t last_step_time;  /* 마지막 스텝 실행 시간 (us) */
  uint32_t step_start_time; /* 스텝 시작 시간 (타임아웃 감지용) */
  bool_t step_pin_state;    /* 현재 STEP 핀 상태 (HIGH/LOW) */
} Motor_t;

#endif