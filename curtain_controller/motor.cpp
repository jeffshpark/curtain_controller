#include "motor.h"

/* MW 내부 전역 인스턴스 */
static Motor_t s_motor;

/*
 * 내부 함수 구현
 */
static void _Motor_Enable(Motor_t* motor) {
  /* ENABLE 액티브 LOW [1]
   * "When set to a logic low,
   *  the internal control enables the outputs" */
  digitalWrite(motor->enable_pin, LOW);
}

static void _Motor_Disable(Motor_t* motor) {
  /* ENABLE HIGH = 출력 비활성화 [1]
   * "When set to a logic high,
   *  the outputs are disabled" */
  digitalWrite(motor->enable_pin, HIGH);
}

static void _Motor_Step(Motor_t* motor,
                        MotorIf_Dir_e dir,
                        uint32_t steps,
                        uint32_t speed_us)
{
  /* 방향 설정 [1] */
  digitalWrite(motor->dir_pin,
    (dir == MOTOR_IF_DIR_FORWARD) ? HIGH : LOW);

  /* STEP 신호 [1]
   * "A low-to-high transition on the STEP
   *  input advances the motor one increment"
   * 최소 펄스폭: HIGH 1us, LOW 1us [1] */
  for (uint32_t i = 0; i < steps; i++) {
    digitalWrite(motor->step_pin, HIGH);
    delayMicroseconds(speed_us);
    digitalWrite(motor->step_pin, LOW);
    delayMicroseconds(speed_us);
  }
}

/*
 * Interface 함수 구현
 */
Ret_e MotorIf_Init(const MotorIf_Config_t* config) {
  if (config == NULL) return RET_ERROR;

  s_motor.step_pin   = config->step_pin;
  s_motor.dir_pin    = config->dir_pin;
  s_motor.enable_pin = config->enable_pin;
  s_motor.sleep_pin  = config->sleep_pin;
  s_motor.reset_pin  = config->reset_pin;
  s_motor.state      = MOTOR_IF_STATE_SLEEP;

  pinMode(s_motor.step_pin,   OUTPUT);
  pinMode(s_motor.dir_pin,    OUTPUT);
  pinMode(s_motor.enable_pin, OUTPUT);
  pinMode(s_motor.sleep_pin,  OUTPUT);
  pinMode(s_motor.reset_pin,  OUTPUT);

  /* 초기 상태 설정 [1] */
  digitalWrite(s_motor.reset_pin,  HIGH); /* 리셋 해제 */
  digitalWrite(s_motor.sleep_pin,  HIGH); /* 정상동작 */
  digitalWrite(s_motor.enable_pin, LOW);  /* 출력 활성화 */
}