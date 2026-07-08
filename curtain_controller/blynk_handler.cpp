#include "blynk_handler.h"
#include "curtain.h"
#include <BlynkSimpleEsp32.h>

static Curtain_t *_curtain;

/* V1: 커튼 열기 */
BLYNK_WRITE(V1)
{
  if (param.asInt() == 1)
  {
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

/* V2: 커튼 닫기 */
BLYNK_WRITE(V2)
{
  if (param.asInt() == 1)
  {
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