#include "timer.h"

/*
 * 시스템 타이머 모듈 구현
 */

/* 하드웨어 타이머 핸들 */
static hw_timer_t *s_timer = NULL;

/* 타이머 카운터 (1ms마다 증가) */
static volatile uint32_t s_timer_counter = 0;

/* 각 태스크 플래그 */
static volatile bool s_motor_process_flag = false;  /* 1ms: 모터 스텝 처리 */
static volatile bool s_blynk_run_flag = false;      /* 5ms: Blynk 실행 */
static volatile bool s_system_state_flag = false;   /* 10ms: 시스템 상태 머신 */
static volatile bool s_wifi_reconnect_flag = false; /* 1000ms: WiFi 재연결 */

/*
 * 하드웨어 타이머 ISR
 * - 1ms 주기로 호출
 * - 각 플래그 설정 (ISR 최소화)
 */
void IRAM_ATTR _TimerISR(void)
{
    s_timer_counter++;

    /* 1ms마다: 모터 스텝 처리 */
    s_motor_process_flag = true;

    /* 5ms마다: Blynk 실행 */
    if (s_timer_counter % 5 == 0)
    {
        s_blynk_run_flag = true;
    }

    /* 10ms마다: 시스템 상태 머신 */
    if (s_timer_counter % 10 == 0)
    {
        s_system_state_flag = true;
    }

    /* 1000ms마다: WiFi 재연결 */
    if (s_timer_counter % 1000 == 0)
    {
        s_wifi_reconnect_flag = true;
    }
}

/*
 * 타이머 초기화
 * setup()에서 호출
 */
void Timer_Init(void)
{
    /* Timer 초기화: 1MHz = 1000000Hz
     * 1ms 주기 = 1000us 알람 설정
     */
    s_timer = timerBegin(1000000);
    timerAttachInterrupt(s_timer, &_TimerISR);
    timerAlarm(s_timer, 1000, true, 0); /* 1000us = 1ms, true = 반복 */

    Serial.println("[TIMER] 시스템 타이머 초기화 완료 (1ms)");
}

/*
 * 타이머 종료
 */
void Timer_Deinit(void)
{
    if (s_timer != NULL)
    {
        timerEnd(s_timer);
        s_timer = NULL;
    }
}

/*
 * 모터 스텝 처리 플래그 확인
 */
bool_t Timer_IsMotorProcessFlagSet(void)
{
    if (s_motor_process_flag)
    {
        s_motor_process_flag = false;
        return TRUE;
    }
    return FALSE;
}

/*
 * Blynk 실행 플래그 확인
 */
bool_t Timer_IsBlynkRunFlagSet(void)
{
    if (s_blynk_run_flag)
    {
        s_blynk_run_flag = false;
        return TRUE;
    }
    return FALSE;
}

/*
 * 시스템 상태 머신 플래그 확인
 */
bool_t Timer_IsSystemStateFlagSet(void)
{
    if (s_system_state_flag)
    {
        s_system_state_flag = false;
        return TRUE;
    }
    return FALSE;
}

/*
 * WiFi 재연결 플래그 확인
 */
bool_t Timer_IsWiFiReconnectFlagSet(void)
{
    if (s_wifi_reconnect_flag)
    {
        s_wifi_reconnect_flag = false;
        return TRUE;
    }
    return FALSE;
}
