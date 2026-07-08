#include "power_manager.h"
#include "motor_if.h"
#include "esp_sleep.h"
#include "esp_wifi.h"
#include <WiFi.h>

Ret_e Power_LightSleep(void)
{
  /* 모터 슬립 먼저 [1] */
  MotorIf_Sleep();

  /* ESP32 WiFi 모뎀 절전 */
  WiFi.setSleep(true);
  esp_wifi_set_ps(WIFI_PS_MIN_MODEM);

  /* 라이트슬립 진입
   * WiFi 패킷 수신시 자동 웨이크업 */
  esp_light_sleep_start();

  return RET_OK;
}

Ret_e Power_WakeUp(void)
{
  /* WiFi 정상동작 복구 */
  WiFi.setSleep(false);
  esp_wifi_set_ps(WIFI_PS_NONE);

  return RET_OK;
}