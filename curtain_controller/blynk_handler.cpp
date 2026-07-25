#include "blynk_handler.h"
#include "curtain.h"
#include "wifi_manager.h"
#include "motor_if.h"
#include <BlynkSimpleEsp32.h>

static Curtain_t *_curtain;

bool_t Blynk_IsConnected(void)
{
  return (Blynk.connected()) ? TRUE : FALSE;
}

static bool_t is_online(void)
{
  return (WiFi_IsConnected() == TRUE && Blynk_IsConnected() == TRUE) ? TRUE : FALSE;
}

/* VPIN_OPEN(정방향 동작) */
BLYNK_WRITE(VPIN_OPEN)
{
  if (_curtain == NULL)
    return;

  if (is_online() == FALSE)
  {
    Blynk_Log("[핸드폰] V0 수신됨 - WiFi 또는 Blynk 미연결로 명령 무시");
    Blynk.virtualWrite(VPIN_STATUS, "오프라인");
    return;
  }

  int v = param.asInt();

  if (v == 1)
  {
    Blynk.virtualWrite(VPIN_CLOSE, 0);
    Blynk_Log("[핸드폰] V0 정방향 회전 명령 수신");
    Ret_e ret = MotorIf_Run(MOTOR_IF_DIR_FORWARD, CURTAIN_SPEED_US);

    if (ret == RET_OK)
    {
      Blynk.virtualWrite(VPIN_STATUS, "정방향");
      Blynk_Log("[커튼] 정방향 회전 시작");
    }
    else if (ret == RET_BUSY)
    {
      Blynk.virtualWrite(VPIN_STATUS, "동작중");
      Blynk_Log("[커튼] 모터 이미 동작 중");
    }
    else
    {
      Blynk.virtualWrite(VPIN_STATUS, "에러");
      Blynk_Log("[커튼] 정방향 회전 실패");
    }
  }
  else if (v == 0)
  {
    Blynk_Log("[핸드폰] V0 정지 명령 수신");
    Ret_e ret = MotorIf_Stop();

    if (ret == RET_OK)
    {
      delay(100);
      MotorIf_Sleep();
      Blynk.virtualWrite(VPIN_STATUS, "정지");
      Blynk_Log("[커튼] 모터 정지 후 슬립 진입");
    }
    else
    {
      Blynk.virtualWrite(VPIN_STATUS, "에러");
      Blynk_Log("[커튼] 정지 실패");
    }
  }
}

/* VPIN_CLOSE(역방향 동작) */
BLYNK_WRITE(VPIN_CLOSE)
{
  if (_curtain == NULL)
    return;

  if (is_online() == FALSE)
  {
    Blynk_Log("[핸드폰] V1 수신됨 - WiFi 또는 Blynk 미연결로 명령 무시");
    Blynk.virtualWrite(VPIN_STATUS, "오프라인");
    return;
  }

  int v = param.asInt();

  if (v == 1)
  {
    Blynk.virtualWrite(VPIN_OPEN, 0);
    Blynk_Log("[핸드폰] V1 역방향 회전 명령 수신");
    Ret_e ret = MotorIf_Run(MOTOR_IF_DIR_BACKWARD, CURTAIN_SPEED_US);

    if (ret == RET_OK)
    {
      Blynk.virtualWrite(VPIN_STATUS, "역방향");
      Blynk_Log("[커튼] 역방향 회전 시작");
    }
    else if (ret == RET_BUSY)
    {
      Blynk.virtualWrite(VPIN_STATUS, "동작중");
      Blynk_Log("[커튼] 모터 이미 동작 중");
    }
    else
    {
      Blynk.virtualWrite(VPIN_STATUS, "에러");
      Blynk_Log("[커튼] 역방향 회전 실패");
    }
  }
  else if (v == 0)
  {
    Blynk_Log("[핸드폰] V1 정지 명령 수신");
    Ret_e ret = MotorIf_Stop();

    if (ret == RET_OK)
    {
      delay(100);
      MotorIf_Sleep();
      Blynk.virtualWrite(VPIN_STATUS, "정지");
      Blynk_Log("[커튼] 모터 정지 후 슬립 진입");
    }
    else
    {
      Blynk.virtualWrite(VPIN_STATUS, "에러");
      Blynk_Log("[커튼] 정지 실패");
    }
  }
}

void Blynk_ResetControlPins(void)
{
  Blynk.virtualWrite(VPIN_OPEN, 0);
  Blynk.virtualWrite(VPIN_CLOSE, 0);
}

Ret_e Blynk_Init(const char *auth,
                 Curtain_t *curtain)
{
  if (auth == NULL || curtain == NULL)
    return RET_ERROR;
  _curtain = curtain;
  Blynk.config(auth);
  return RET_OK;
}

void Blynk_Run(void)
{
  Blynk.run();
}

void Blynk_NotifyError(void)
{
  Blynk.virtualWrite(VPIN_STATUS, "에러");
}

void Blynk_NotifyNormal(void)
{
  Blynk.virtualWrite(VPIN_STATUS, "정상");
}

void Blynk_Log(const char *message)
{
  Serial.println(message);
  if (Blynk_IsConnected())
  {
    Blynk.virtualWrite(VPIN_STATUS, message);
    //Blynk.virtualWrite(VPIN_TERMINAL, "\n");
    Blynk.virtualWrite(VPIN_TERMINAL, message);
  }
}