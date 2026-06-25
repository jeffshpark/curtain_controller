#include "blynk_handler.h"
#include <BlynkSimpleEsp32.h>

static Curtain_t *_curtain;

/* V1: 커튼 열기 */
BLYNK_WRITE(V1)
{
  if (param.asInt() == 1)
  {
    Ret_e ret = Curtain_Open(_curtain);
    if (ret == RET_OK)
    {
      Blynk.virtualWrite(VPIN_STATUS, "열림");
    }
  }
}

/* V2: 커튼 닫기 */
BLYNK_WRITE(V2)
{
  if (param.asInt() == 1)
  {
    Ret_e ret = Curtain_Close(_curtain);
    if (ret == RET_OK)
    {
      Blynk.virtualWrite(VPIN_STATUS, "닫힘");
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