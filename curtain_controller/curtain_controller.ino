#define BLYNK_TEMPLATE_ID   "여기에 ID"
#define BLYNK_TEMPLATE_NAME "커튼제어기"
#define BLYNK_AUTH_TOKEN    "여기에 토큰"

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

void setup() {
  Serial.begin(115200);

  /* MW 초기화 (Interface 통해서) */
  MotorIf_Config_t motor_config = {
    .step_pin   = STEP_PIN,
    .dir_pin    = DIR_PIN,
    .enable_pin = ENABLE_PIN,
    .sleep_pin  = SLEEP_PIN,
    .reset_pin  = RESET_PIN
  };
  MotorIf_Init(&motor_config);

  /* Application 초기화 */
  Curtain_Init(&g_curtain,
               CURTAIN_TOTAL_STEPS,
               CURTAIN_SPEED_US);

  WiFi_Init(WIFI_SSID, WIFI_PASSWORD);
  Blynk_Init(BLYNK_AUTH_TOKEN, &g_curtain);

  /* 초기 슬립 */
  MotorIf_Sleep();
}

void loop() {
  WiFi_Reconnect();
  Blynk_Run();
  Power_LightSleep();
  Power_WakeUp();
}