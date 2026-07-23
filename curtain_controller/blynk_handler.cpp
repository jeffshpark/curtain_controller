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

/* V0: 정방향 회전 제어 (1: 정방향 회전, 0: 정지) */
BLYNK_WRITE(V0)
{
  if (_curtain == NULL)
    return;

  if (is_online() == FALSE)
  {
    Serial.println("[핸드폰] V0 수신됨 - WiFi 또는 Blynk 미연결로 명령 무시");
    Blynk.virtualWrite(VPIN_STATUS, "오프라인");
    return;
  }

  int v = param.asInt();

  if (v == 1)
  {
    Blynk.virtualWrite(V1, 0);
    Serial.println("[핸드폰] V0 정방향 회전 명령 수신");
    Ret_e ret = MotorIf_Run(MOTOR_IF_DIR_FORWARD, CURTAIN_SPEED_US);

    if (ret == RET_OK)
    {
      Blynk.virtualWrite(VPIN_STATUS, "정방향");
      Serial.println("[커튼] 정방향 회전 시작");
    }
    else if (ret == RET_BUSY)
    {
      Blynk.virtualWrite(VPIN_STATUS, "동작중");
      Serial.println("[커튼] 모터 이미 동작 중");
    }
    else
    {
      Blynk.virtualWrite(VPIN_STATUS, "에러");
      Serial.println("[커튼] 정방향 회전 실패");
    }
  }
  else if (v == 0)
  {
    Serial.println("[핸드폰] V0 정지 명령 수신");
    Ret_e ret = MotorIf_Stop();

    if (ret == RET_OK)
    {
      delay(100);
      MotorIf_Sleep();
      Blynk.virtualWrite(VPIN_STATUS, "정지");
      Serial.println("[커튼] 모터 정지 후 슬립 진입");
    }
    else
    {
      Blynk.virtualWrite(VPIN_STATUS, "에러");
      Serial.println("[커튼] 정지 실패");
    }
  }
}

/* V1: 역방향 회전 제어 (1: 역방향 회전, 0: 정지) */
BLYNK_WRITE(V1)
{
  if (_curtain == NULL)
    return;

  if (is_online() == FALSE)
  {
    Serial.println("[핸드폰] V1 수신됨 - WiFi 또는 Blynk 미연결로 명령 무시");
    Blynk.virtualWrite(VPIN_STATUS, "오프라인");
    return;
  }

  int v = param.asInt();

  if (v == 1)
  {
    Blynk.virtualWrite(V0, 0);
    Serial.println("[핸드폰] V1 역방향 회전 명령 수신");
    Ret_e ret = MotorIf_Run(MOTOR_IF_DIR_BACKWARD, CURTAIN_SPEED_US);

    if (ret == RET_OK)
    {
      Blynk.virtualWrite(VPIN_STATUS, "역방향");
      Serial.println("[커튼] 역방향 회전 시작");
    }
    else if (ret == RET_BUSY)
    {
      Blynk.virtualWrite(VPIN_STATUS, "동작중");
      Serial.println("[커튼] 모터 이미 동작 중");
    }
    else
    {
      Blynk.virtualWrite(VPIN_STATUS, "에러");
      Serial.println("[커튼] 역방향 회전 실패");
    }
  }
  else if (v == 0)
  {
    Serial.println("[핸드폰] V1 정지 명령 수신");
    Ret_e ret = MotorIf_Stop();

    if (ret == RET_OK)
    {
      delay(100);
      MotorIf_Sleep();
      Blynk.virtualWrite(VPIN_STATUS, "정지");
      Serial.println("[커튼] 모터 정지 후 슬립 진입");
    }
    else
    {
      Blynk.virtualWrite(VPIN_STATUS, "에러");
      Serial.println("[커튼] 정지 실패");
    }
  }
}

void Blynk_ResetControlPins(void)
{
  Blynk.virtualWrite(V0, 0);
  Blynk.virtualWrite(V1, 0);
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