/* Common Layer */
#include "common.h"

/* MW Layer - Interface만 참조 */
#include "motor_if.h"
#include "timer.h"

/* Application Layer */
#include "curtain.h"
#include "wifi_manager.h"
#include "blynk_handler.h"
#include "power_manager.h"

/* 전역 객체 */
static Curtain_t g_curtain;
static System_Mode_e g_system_mode = SYSTEM_MODE_NORMAL;

/* ===== 태스크 함수들 ===== */

/*
 * Task 10ms: 시스템 상태 머신
 * - 모터 상태 모니터링
 * - NORMAL/SLEEP/ERROR 모드 전환
 */
void Task_SystemStateMachine(void)
{
  static MotorIf_State_e prev_motor_state = MOTOR_IF_STATE_IDLE;
  MotorIf_State_e motor_state = MotorIf_GetState();

  if (prev_motor_state == MOTOR_IF_STATE_RUNNING &&
      (motor_state == MOTOR_IF_STATE_IDLE || motor_state == MOTOR_IF_STATE_SLEEP))
  {
    Blynk_ResetControlPins();
  }

  switch (g_system_mode)
  {
  case SYSTEM_MODE_NORMAL:
  {
    /* 모터 에러 체크 */
    if (motor_state == MOTOR_IF_STATE_ERROR)
    {
      Serial.println("[ERROR] 모터 에러 발생!");
      g_system_mode = SYSTEM_MODE_ERROR;
      break;
    }
    break;
  }

  case SYSTEM_MODE_SLEEP:
  {
    /* Sleep 모드: 절전 모드 */
    Serial.println("[MODE] Sleep - 절전 진입");

    /* 모터와 ESP32 절전 */
    Power_LightSleep(); // WiFi 패킷 수신 시 자동 웨이크업
    Power_WakeUp();

    /* 웨이크업 후 Normal 모드 복귀 */
    Serial.println("[TRANSITION] Sleep → Normal (WiFi 패킷 수신)");
    g_system_mode = SYSTEM_MODE_NORMAL;
    break;
  }

  case SYSTEM_MODE_ERROR:
  {
    /* Error 모드: 에러 처리 */
    Serial.println("[MODE] Error - 모터 에러 상태");

    /* Blynk를 통해 사용자에게 알림 */
    Blynk_NotifyError();

    /* 모터 리셋 시도 */
    if (MotorIf_Reset() == RET_OK)
    {
      Serial.println("[TRANSITION] Error → Normal (모터 에러 해제)");
      Blynk_NotifyNormal();
      g_system_mode = SYSTEM_MODE_NORMAL;
    }
    else
    {
      /* 에러 해제 실패 시 대기 */
      Serial.println("[ERROR] 모터 리셋 실패, 재시도 중...");
    }
    break;
  }

  default:
    /* 비정상 상태 - Normal로 복귀 */
    Serial.println("[WARNING] 알 수 없는 모드, Normal로 복귀");
    g_system_mode = SYSTEM_MODE_NORMAL;
    break;
  }

  prev_motor_state = motor_state;
}

/*
 * Task 5ms: Blynk 실행
 * - 핸드폰으로부터 커튼 제어 명령 처리
 */
void Task_BlynkRun(void)
{
  if (g_system_mode == SYSTEM_MODE_NORMAL)
  {
    Blynk_Run();
  }
}

/*
 * Task 1000ms: WiFi 재연결 체크
 * - WiFi 연결 상태 모니터링 및 재연결
 */
void Task_WiFiReconnect(void)
{
  if (g_system_mode == SYSTEM_MODE_NORMAL)
  {
    WiFi_Reconnect();
  }
}

/* ===== 초기화 및 메인 루프 ===== */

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

  /* ESP32 부팅 초기 안정화 대기 (0.5초) */
  /* STEP 핀의 노이즈 신호를 차단하기 위해 ENABLE 핀을 비활성화 후 대기 */
  delay(500);

  /* Application 초기화 */
  Curtain_Init(&g_curtain,
               CURTAIN_TOTAL_STEPS,
               CURTAIN_SPEED_US);

  WiFi_Init(WIFI_SSID, WIFI_PASSWORD);
  Blynk_Init(BLYNK_AUTH_TOKEN, &g_curtain);

  /* 타이머 초기화 (모든 태스크 플래그 관리: 1ms, 5ms, 10ms, 1000ms) */
  Timer_Init();

  Serial.println("커튼 제어기 초기화 완료!");
}

void loop()
{
  /* 모터 타이머 기반 처리 (1ms) */
  if (Timer_IsMotorProcessFlagSet())
  {
    MotorIf_Process();
  }

  /* Blynk 처리 (5ms) */
  if (Timer_IsBlynkRunFlagSet())
  {
    Task_BlynkRun();
  }

  /* 시스템 상태 머신 처리 (10ms) */
  if (Timer_IsSystemStateFlagSet())
  {
    Task_SystemStateMachine();
  }

  /* WiFi 재연결 처리 (1000ms) */
  if (Timer_IsWiFiReconnectFlagSet())
  {
    Task_WiFiReconnect();
  }
}