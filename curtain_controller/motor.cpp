#include "motor.h"
#include "timer.h"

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
  s_motor.state = MOTOR_IF_STATE_IDLE;

  /* 스텝 진행 상태 초기화 */
  s_motor.current_step = 0;
  s_motor.target_steps = 0;
  s_motor.direction = MOTOR_IF_DIR_FORWARD;
  s_motor.speed_us = 0;
  s_motor.last_step_time = 0;
  s_motor.step_start_time = 0;
  s_motor.step_pin_state = FALSE;

  pinMode(s_motor.step_pin, OUTPUT);
  pinMode(s_motor.dir_pin, OUTPUT);
  pinMode(s_motor.enable_pin, OUTPUT);
  pinMode(s_motor.sleep_pin, OUTPUT);
  pinMode(s_motor.reset_pin, OUTPUT);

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

  /* 이동 파라미터 설정 (비블로킹) */
  s_motor.target_steps = cmd->steps;
  s_motor.current_step = 0;
  s_motor.direction = cmd->dir;
  s_motor.speed_us = cmd->speed_us;
  s_motor.step_start_time = millis();
  s_motor.last_step_time = micros();
  s_motor.step_pin_state = FALSE;

  /* 방향 설정 [1] */
  digitalWrite(s_motor.dir_pin,
               (cmd->dir == MOTOR_IF_DIR_FORWARD) ? HIGH : LOW);

  /* 모터 활성화 및 상태 변경 */
  _Motor_Enable(&s_motor);
  s_motor.state = MOTOR_IF_STATE_RUNNING;

  Serial.print("[MOTOR] 이동 시작: ");
  Serial.print(cmd->steps);
  Serial.println(" 스텝");

  return RET_OK;
}

Ret_e MotorIf_Run(MotorIf_Dir_e dir, uint32_t speed_us)
{
  if (s_motor.state == MOTOR_IF_STATE_ERROR)
    return RET_ERROR;

  if (s_motor.state == MOTOR_IF_STATE_SLEEP)
  {
    MotorIf_WakeUp();
  }

  if (s_motor.state == MOTOR_IF_STATE_RUNNING)
  {
    if (s_motor.direction == dir)
      return RET_OK;

    s_motor.state = MOTOR_IF_STATE_IDLE;
  }

  /* Blynk V0/V1 제어는 5000 스텝에서 자동 종료되도록 제한 */
  s_motor.target_steps = CURTAIN_TOTAL_STEPS;
  s_motor.current_step = 0;
  s_motor.direction = dir;
  s_motor.speed_us = speed_us;
  s_motor.step_start_time = millis();
  s_motor.last_step_time = micros();
  s_motor.step_pin_state = FALSE;

  digitalWrite(s_motor.dir_pin,
               (dir == MOTOR_IF_DIR_FORWARD) ? HIGH : LOW);

  _Motor_Enable(&s_motor);
  s_motor.state = MOTOR_IF_STATE_RUNNING;

  Serial.print("[MOTOR] 연속 회전 시작 (최대 ");
  Serial.print(CURTAIN_TOTAL_STEPS);
  Serial.println(" 스텝)");
  return RET_OK;
}

Ret_e MotorIf_Stop(void)
{
  if (s_motor.state == MOTOR_IF_STATE_SLEEP || s_motor.state == MOTOR_IF_STATE_ERROR)
    return RET_ERROR;

  digitalWrite(s_motor.step_pin, LOW);
  _Motor_Disable(&s_motor);
  s_motor.state = MOTOR_IF_STATE_IDLE;
  s_motor.current_step = 0;
  s_motor.target_steps = 0;
  s_motor.step_pin_state = FALSE;

  Serial.println("[MOTOR] 정지");
  return RET_OK;
}

/*
 * 모터 스텝 진행 처리 (태스크에서 주기적으로 호출)
 * - 한 번 호출될 때마다 스텝 펄스의 HIGH 또는 LOW 처리
 * - speed_us 간격으로 HIGH/LOW 토글
 */
void MotorIf_Process(void)
{
  /* RUNNING 상태가 아니면 처리 안 함 */
  if (s_motor.state != MOTOR_IF_STATE_RUNNING)
    return;

  uint32_t current_time_us = micros();

  /* 타임아웃 체크 */
  uint32_t expected_time_ms;
  if (s_motor.target_steps == MOTOR_IF_STEPS_CONTINUOUS)
  {
    expected_time_ms = UINT32_MAX;
  }
  else
  {
    expected_time_ms = (s_motor.target_steps * s_motor.speed_us * 2) / 1000 + 5000;
  }

  if (millis() - s_motor.step_start_time > expected_time_ms)
  {
    Serial.println("[MOTOR] 타임아웃 감지!");
    s_motor.state = MOTOR_IF_STATE_ERROR;
    _Motor_Disable(&s_motor);
    return;
  }

  /* speed_us 간격 체크 */
  if (current_time_us - s_motor.last_step_time < s_motor.speed_us)
    return;

  /* STEP 핀 토글 */
  if (!s_motor.step_pin_state)
  {
    /* LOW → HIGH */
    digitalWrite(s_motor.step_pin, HIGH);
    s_motor.step_pin_state = TRUE;
  }
  else
  {
    /* HIGH → LOW (한 스텝 완료) */
    digitalWrite(s_motor.step_pin, LOW);
    s_motor.step_pin_state = FALSE;

    if (s_motor.target_steps != MOTOR_IF_STEPS_CONTINUOUS)
    {
      s_motor.current_step++;

      /* 목표 스텝 도달 확인 */
      if (s_motor.current_step >= s_motor.target_steps)
      {
        Serial.println("[MOTOR] 이동 완료! 슬립 진입");
        digitalWrite(s_motor.step_pin, LOW);
        s_motor.state = MOTOR_IF_STATE_IDLE;
        s_motor.current_step = 0;
        s_motor.target_steps = 0;
        s_motor.step_pin_state = FALSE;
        MotorIf_Sleep();
        return;
      }
    }
  }

  s_motor.last_step_time = current_time_us;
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