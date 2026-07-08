#include "common.h"
#include "motor_if.h"
#include <BlynkSimpleEsp32.h>

static bool g_move_requested = false;
static MotorIf_Dir_e g_requested_dir = MOTOR_IF_DIR_FORWARD;

BLYNK_WRITE(V0)
{
  int value = param.asInt();

  if (value == 0)
  {
    g_requested_dir = MOTOR_IF_DIR_FORWARD;
    g_move_requested = true;
    Serial.println("[Blynk] V0 = 0 -> 정방향 모터 동작");
  }
  else if (value == 1)
  {
    g_requested_dir = MOTOR_IF_DIR_BACKWARD;
    g_move_requested = true;
    Serial.println("[Blynk] V0 = 1 -> 역방향 모터 동작");
  }
}

void setup()
{
  Serial.begin(115200);

  MotorIf_Config_t motor_config = {
      .step_pin = STEP_PIN,
      .dir_pin = DIR_PIN,
      .enable_pin = ENABLE_PIN,
      .sleep_pin = SLEEP_PIN,
      .reset_pin = RESET_PIN};

  MotorIf_Init(&motor_config);
  delay(500);

  Blynk.begin(BLYNK_AUTH_TOKEN, WIFI_SSID, WIFI_PASSWORD);

  Serial.println("모터 제어기 초기화 완료!");
}

void loop()
{
  Blynk.run();

  if (g_move_requested)
  {
    if (MotorIf_GetState() == MOTOR_IF_STATE_RUNNING)
    {
      Serial.println("[모터] 이미 동작 중이어서 대기합니다.");
    }
    else
    {
      MotorIf_Cmd_t cmd = {
          .dir = g_requested_dir,
          .steps = CURTAIN_TOTAL_STEPS,
          .speed_us = CURTAIN_SPEED_US};

      MotorIf_WakeUp();
      Ret_e ret = MotorIf_Move(&cmd);
      MotorIf_Sleep();

      if (ret == RET_OK)
      {
        Serial.println("[모터] 동작 완료");
      }
      else
      {
        Serial.println("[모터] 동작 실패");
      }
    }

    g_move_requested = false;
  }

  delay(10);
}