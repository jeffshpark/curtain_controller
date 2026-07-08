#include "motor.h"

/* MW 내부 전역 인스턴스 */
static Motor_t s_motor;

/*
 * 내부 함수 구현
 */
static void _Motor_Enable(Motor_t *motor)
{
  /* ENABLE 액티브 LOW [1]
   * "When set to a logic low,
   *  the internal control enables the outputs" */
  digitalWrite(motor->enable_pin, LOW);
}

static void _Motor_Disable(Motor_t *motor)
{
  /* ENABLE HIGH = 출력 비활성화 [1]
   * "When set to a logic high,
   *  the outputs are disabled" */
  digitalWrite(motor->enable_pin, HIGH);
}

static void _Motor_Step(Motor_t *motor,
                        MotorIf_Dir_e dir,
                        uint32_t steps,
                        uint32_t speed_us)
{
  /* 방향 설정 [1] */
  digitalWrite(motor->dir_pin,
               (dir == MOTOR_IF_DIR_FORWARD) ? HIGH : LOW);

  /* 타임아웃 계산 [1] */
  /* 한 스텝: speed_us * 2 (HIGH + LOW) */
  /* 예: 10,000 스텝 * 500µs * 2 = 10,000ms = 10초 */
  /* 안전마진 추가: 5초 */
  uint32_t expected_time_ms = (steps * speed_us * 2) / 1000 + 5000;
  uint32_t step_start_time = millis();

  /* STEP 신호 [1]
   * "A low-to-high transition on the STEP
   *  input advances the motor one increment"
   * 최소 펄스폭: HIGH 1us, LOW 1us [1] */
  for (uint32_t i = 0; i < steps; i++)
  {
    /* 타임아웃 감지 */
    if (millis() - step_start_time > expected_time_ms)
    {
      Serial.println("[MOTOR] 타임아웃 감지!");
      motor->state = MOTOR_IF_STATE_ERROR;
      return;
    }

    /* 전류 감지 (FAULT 핀 체크) */
    /* FAULT 핀이 LOW이면 과전류 발생 */
    if (digitalRead(motor->fault_pin) == LOW)
    {
      Serial.println("[MOTOR] 과전류 감지!");
      motor->state = MOTOR_IF_STATE_ERROR;
      return;
    }

    digitalWrite(motor->step_pin, HIGH);
    delayMicroseconds(speed_us);
    digitalWrite(motor->step_pin, LOW);
    delayMicroseconds(speed_us);
  }
}

/*
 * Interface 함수 구현
 */
Ret_e MotorIf_Init(const MotorIf_Config_t *config)
{
  if (config == NULL)
    return RET_ERROR;

  s_motor.step_pin = config->step_pin;
  s_motor.dir_pin = config->dir_pin;
  s_motor.enable_pin = config->enable_pin;
  s_motor.sleep_pin = config->sleep_pin;
  s_motor.reset_pin = config->reset_pin;
  s_motor.fault_pin = config->fault_pin;
  s_motor.state = MOTOR_IF_STATE_IDLE;
  s_motor.step_start_time = 0;

  pinMode(s_motor.step_pin, OUTPUT);
  pinMode(s_motor.dir_pin, OUTPUT);
  pinMode(s_motor.enable_pin, OUTPUT);
  pinMode(s_motor.sleep_pin, OUTPUT);
  pinMode(s_motor.reset_pin, OUTPUT);
  pinMode(s_motor.fault_pin, INPUT); /* FAULT 핀 입력 */

  /* 초기 상태 설정 [1] */
  digitalWrite(s_motor.reset_pin, HIGH);  /* 리셋 해제 */
  digitalWrite(s_motor.sleep_pin, HIGH);  /* 정상동작 */
  digitalWrite(s_motor.enable_pin, HIGH); /* 출력 비활성화 - 부팅 노이즈 차단 */

  return RET_OK;
}

Ret_e MotorIf_Move(const MotorIf_Cmd_t *cmd)
{
  if (cmd == NULL)
    return RET_ERROR;
  if (s_motor.state == MOTOR_IF_STATE_SLEEP)
    return RET_ERROR;
  if (s_motor.state == MOTOR_IF_STATE_RUNNING)
    return RET_BUSY;

  s_motor.state = MOTOR_IF_STATE_RUNNING;
  _Motor_Enable(&s_motor);
  _Motor_Step(&s_motor, cmd->dir, cmd->steps, cmd->speed_us);
  s_motor.state = MOTOR_IF_STATE_IDLE;

  return RET_OK;
}

Ret_e MotorIf_Sleep(void)
{
  if (s_motor.state == MOTOR_IF_STATE_RUNNING)
    return RET_BUSY;

  /* A4988 슬립모드: SLEEP핀 LOW [1] */
  digitalWrite(s_motor.sleep_pin, LOW);
  _Motor_Disable(&s_motor);
  s_motor.state = MOTOR_IF_STATE_SLEEP;

  return RET_OK;
}

Ret_e MotorIf_WakeUp(void)
{
  /* A4988 웨이크업: SLEEP핀 HIGH [1] */
  digitalWrite(s_motor.sleep_pin, HIGH);
  _Motor_Enable(&s_motor);
  s_motor.state = MOTOR_IF_STATE_IDLE;

  /* Wake up 후 안정화 대기 [1] */
  delayMicroseconds(1000);

  return RET_OK;
}

Ret_e MotorIf_Reset(void)
{
  /* RESET핀 펄스 [1]
   * "A low pulse on this pin will reset
   *  all step positions and outputs" */
  digitalWrite(s_motor.reset_pin, LOW);
  delayMicroseconds(10);
  digitalWrite(s_motor.reset_pin, HIGH);
  delayMicroseconds(10);

  s_motor.state = MOTOR_IF_STATE_IDLE;
  return RET_OK;
}

MotorIf_State_e MotorIf_GetState(void)
{
  return s_motor.state;
}