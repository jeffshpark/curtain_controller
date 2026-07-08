#include "wifi_manager.h"
#include <WiFi.h>

static const char *_ssid;
static const char *_password;

Ret_e WiFi_Init(const char *ssid,
                const char *password)
{
  if (ssid == NULL || password == NULL)
    return RET_ERROR;

  _ssid = ssid;
  _password = password;

  WiFi.begin(_ssid, _password);

  Serial.print("WiFi 연결 중");
  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi 연결 완료!");

  return RET_OK;
}

bool_t WiFi_IsConnected(void)
{
  return (WiFi.status() == WL_CONNECTED) ? TRUE : FALSE;
}

Ret_e WiFi_Reconnect(void)
{
  if (!WiFi_IsConnected())
  {
    WiFi.begin(_ssid, _password);
  }
  return RET_OK;
}