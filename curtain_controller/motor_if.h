#ifndef MOTOR_IF_H
#define MOTOR_IF_H

#include "global_typedef.h"

/*
 * Middleware Interface 규격
 * - Application Layer에서
 *   이 Interface를 통해서만 Motor 접근 가능
 * - Motor 내부 구현에 직접 접근 금지
 */

/* 모터 방향 타입 [1] */
typedef enum
{
  MOTOR_IF_DIR_FORWARD = 0,
  MOTOR_IF_DIR_BACKWARD = 1
} MotorIf_Dir_e;

/* 모터 상태 타입 */
typedef enum
{
  MOTOR_IF_STATE_IDLE = 0,
  MOTOR_IF_STATE_RUNNING = 1,
  MOTOR_IF_STATE_SLEEP = 2,
  MOTOR_IF_STATE_ERROR = 3
} MotorIf_State_e;

/* 모터 설정 타입 */
typedef struct
{
  uint8_t step_pin;
  uint8_t dir_pin;
  uint8_t enable_pin;
  uint8_t sleep_pin;
  uint8_t reset_pin;
} MotorIf_Config_t;

/* 모터 제어 커맨드 타입 */
typedef struct
{
  MotorIf_Dir_e dir;
  uint32_t steps;
  uint32_t speed_us;
} MotorIf_Cmd_t;

#define MOTOR_IF_STEPS_CONTINUOUS UINT32_MAX

/*
 * Interface 함수 선언
 * Application → MW 방향만 허용
 * MW → Application 역방향 금지!
 */
Ret_e MotorIf_Init(const MotorIf_Config_t *config);
Ret_e MotorIf_Move(const MotorIf_Cmd_t *cmd);
Ret_e MotorIf_Run(MotorIf_Dir_e dir, uint32_t speed_us);
Ret_e MotorIf_Stop(void);
void MotorIf_Process(void); /* Timer ISR에서 1ms 주기로 호출 */
Ret_e MotorIf_Sleep(void);
Ret_e MotorIf_WakeUp(void);
Ret_e MotorIf_Reset(void);
MotorIf_State_e MotorIf_GetState(void);

#endif