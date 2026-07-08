#include "blynk_handler.h"
#include "curtain.h"

Ret_e Blynk_Init(const char *auth,
                 Curtain_t *curtain)
{
  (void)auth;
  (void)curtain;
  return RET_OK;
}

void Blynk_Run(void)
{
}

void Blynk_NotifyError(void)
{
}

void Blynk_NotifyNormal(void)
{
}