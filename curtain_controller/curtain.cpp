#include "curtain.h"
#include "motor_if.h"

Ret_e Curtain_Init(Curtain_t *curtain,
                   uint32_t total_steps,
                   uint32_t speed_us)
{
  if (curtain == NULL)
    return RET_ERROR;

  curtain->state = CURTAIN_STATE_CLOSED;
  curtain->total_steps = total_steps;
  curtain->speed_us = speed_us;

  return RET_OK;
}

Ret_e Curtain_Open(Curtain_t *curtain)
{
  if (curtain == NULL)
    return RET_ERROR;
  if (curtain->state == CURTAIN_STATE_OPEN)
    return RET_OK;
  if (MotorIf_GetState() == MOTOR_IF_STATE_RUNNING)
    return RET_BUSY;

  MotorIf_Cmd_t cmd = {
      .dir = MOTOR_IF_DIR_FORWARD,
      .steps = curtain->total_steps,
      .speed_us = curtain->speed_us};

  /* MW Interface 통해서만 접근! */
  MotorIf_WakeUp();
  Ret_e ret = MotorIf_Move(&cmd);
  /* 슬립은 시스템 상태 머신에서 처리 */

  if (ret == RET_OK)
  {
    curtain->state = CURTAIN_STATE_OPEN;
  }

  return ret;
}

Ret_e Curtain_Close(Curtain_t *curtain)
{
  if (curtain == NULL)
    return RET_ERROR;
  if (curtain->state == CURTAIN_STATE_CLOSED)
    return RET_OK;
  if (MotorIf_GetState() == MOTOR_IF_STATE_RUNNING)
    return RET_BUSY;

  MotorIf_Cmd_t cmd = {
      .dir = MOTOR_IF_DIR_BACKWARD,
      .steps = curtain->total_steps,
      .speed_us = curtain->speed_us};

  /* MW Interface 통해서만 접근! */
  MotorIf_WakeUp();
  Ret_e ret = MotorIf_Move(&cmd);
  /* 슬립은 시스템 상태 머신에서 처리 */

  if (ret == RET_OK)
  {
    curtain->state = CURTAIN_STATE_CLOSED;
  }

  return ret;
}

Curtain_State_e Curtain_GetState(const Curtain_t *curtain)
{
  return curtain->state;
}