/* Common Layer */
#include "common.h"

/* MW Layer - Interface만 참조 */
#include "motor_if.h"

/* Application Layer */
#include "curtain.h"
#include "wifi_manager.h"
#include "blynk_handler.h"
#include "power_manager.h"

/* 전역 객체 */
static Curtain_t g_curtain;
static System_Mode_e g_system_mode = SYSTEM_MODE_NORMAL;

void setup()
{
  Serial.begin(115200);

  /* MW 초기화 (Interface 통해서) */
  MotorIf_Config_t motor_config = {
      .step_pin = STEP_PIN,
      .dir_pin = DIR_PIN,
      .enable_pin = ENABLE_PIN,
      .sleep_pin = SLEEP_PIN,
      .reset_pin = RESET_PIN};
  MotorIf_Init(&motor_config);

  /* Application 초기화 */
  Curtain_Init(&g_curtain,
               CURTAIN_TOTAL_STEPS,
               CURTAIN_SPEED_US);

  WiFi_Init(WIFI_SSID, WIFI_PASSWORD);
  Blynk_Init(BLYNK_AUTH_TOKEN, &g_curtain);

  Serial.println("커튼 제어기 초기화 완료!");
}

void loop()
{
  switch (g_system_mode)
  {
  case SYSTEM_MODE_NORMAL:
    /* Normal 모드: 정상 동작 */
    Serial.println("[MODE] Normal");

    /* WiFi 재연결 체크 */
    WiFi_Reconnect();

    /* Blynk 명령 처리 (커튼 제어) */
    Blynk_Run();

    /* 모터 에러 체크 */
    if (MotorIf_GetState() == MOTOR_IF_STATE_ERROR)
    {
      Serial.println("[ERROR] 모터 에러 발생!");
      g_system_mode = SYSTEM_MODE_ERROR;
      break;
    }

    /* 모터 IDLE 상태면 절전 모드 진입 */
    if (MotorIf_GetState() == MOTOR_IF_STATE_IDLE)
    {
      Serial.println("[TRANSITION] Normal → Sleep");
      g_system_mode = SYSTEM_MODE_SLEEP;
    }

    delay(10);
    break;

  case SYSTEM_MODE_SLEEP:
    /* Sleep 모드: 절전 모드 */
    Serial.println("[MODE] Sleep - 절전 진입");

    /* 모터와 ESP32 절전 */
    Power_LightSleep(); // WiFi 패킷 수신 시 자동 웨이크업
    Power_WakeUp();

    /* 와이파이 재연결 감지 시 Normal 모드 복귀 */
    Serial.println("[TRANSITION] Sleep → Normal (WiFi 패킷 수신)");
    g_system_mode = SYSTEM_MODE_NORMAL;
    break;

  case SYSTEM_MODE_ERROR:
    /* Error 모드: 에러 처리 */
    Serial.println("[MODE] Error - 모터 에러 상태");

    /* 모터 리셋 시도 */
    if (MotorIf_Reset() == RET_OK)
    {
      Serial.println("[TRANSITION] Error → Normal (모터 에러 해제)");
      g_system_mode = SYSTEM_MODE_NORMAL;
    }
    else
    {
      /* 에러 해제 실패 시 대기 */
      Serial.println("[ERROR] 모터 리셋 실패, 재시도 중...");
      delay(1000);
    }
    break;

  default:
    /* 비정상 상태 - Normal로 복귀 */
    Serial.println("[WARNING] 알 수 없는 모드, Normal로 복귀");
    g_system_mode = SYSTEM_MODE_NORMAL;
    break;
  }
}