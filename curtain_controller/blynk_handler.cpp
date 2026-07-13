#include "blynk_handler.h"
#include "curtain.h"
#include "wifi_manager.h"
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

/* V0: 방향 제어 (0: 정방향=열기, 1: 역방향=닫기) */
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

  if (v == 0)
  {
    Serial.println("[핸드폰] V0 정방향 명령 수신");
    Ret_e ret = Curtain_Open(_curtain);

    if (ret == RET_OK)
    {
      Blynk.virtualWrite(VPIN_STATUS, "열림");
      Serial.println("[커튼] 열기 완료");
    }
    else if (ret == RET_BUSY)
    {
      Blynk.virtualWrite(VPIN_STATUS, "동작중");
      Serial.println("[커튼] 모터 동작 중 - 대기");
    }
    else
    {
      Blynk.virtualWrite(VPIN_STATUS, "에러");
      Serial.println("[커튼] 열기 실패");
    }
  }
  else if (v == 1)
  {
    Serial.println("[핸드폰] V0 역방향 명령 수신");
    Ret_e ret = Curtain_Close(_curtain);

    if (ret == RET_OK)
    {
      Blynk.virtualWrite(VPIN_STATUS, "닫힘");
      Serial.println("[커튼] 닫기 완료");
    }
    else if (ret == RET_BUSY)
    {
      Blynk.virtualWrite(VPIN_STATUS, "동작중");
      Serial.println("[커튼] 모터 동작 중 - 대기");
    }
    else
    {
      Blynk.virtualWrite(VPIN_STATUS, "에러");
      Serial.println("[커튼] 닫기 실패");
    }
  }
}

// V1: 커튼 열기
/*BLYNK_WRITE(V1)
{
  if (param.asInt() == 1)
  {
    if (_curtain == NULL)
      return;

    if (is_online() == FALSE)
    {
      Serial.println("[핸드폰] V1 수신됨 - WiFi 또는 Blynk 미연결로 명령 무시");
      Blynk.virtualWrite(VPIN_STATUS, "오프라인");
      return;
    }

    Serial.println("[핸드폰] 커튼 열기 명령 수신");
    Ret_e ret = Curtain_Open(_curtain);

    if (ret == RET_OK)
    {
      Blynk.virtualWrite(VPIN_STATUS, "열림");
      Serial.println("[커튼] 열기 완료");
    }
    else if (ret == RET_BUSY)
    {
      Blynk.virtualWrite(VPIN_STATUS, "동작중");
      Serial.println("[커튼] 모터 동작 중 - 대기");
    }
    else
    {
      Blynk.virtualWrite(VPIN_STATUS, "에러");
      Serial.println("[커튼] 열기 실패");
    }
  }
}

// V2: 커튼 닫기
BLYNK_WRITE(V2)
{
  if (param.asInt() == 1)
  {
    if (_curtain == NULL)
      return;

    if (is_online() == FALSE)
    {
      Serial.println("[핸드폰] V2 수신됨 - WiFi 또는 Blynk 미연결로 명령 무시");
      Blynk.virtualWrite(VPIN_STATUS, "오프라인");
      return;
    }

    Serial.println("[핸드폰] 커튼 닫기 명령 수신");
    Ret_e ret = Curtain_Close(_curtain);

    if (ret == RET_OK)
    {
      Blynk.virtualWrite(VPIN_STATUS, "닫힘");
      Serial.println("[커튼] 닫기 완료");
    }
    else if (ret == RET_BUSY)
    {
      Blynk.virtualWrite(VPIN_STATUS, "동작중");
      Serial.println("[커튼] 모터 동작 중 - 대기");
    }
    else
    {
      Blynk.virtualWrite(VPIN_STATUS, "에러");
      Serial.println("[커튼] 닫기 실패");
    }
  }
}*/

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