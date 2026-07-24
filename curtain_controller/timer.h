#ifndef TIMER_H
#define TIMER_H

#include "global_typedef.h"

/*
 * 시스템 타이머 모듈
 * - 하드웨어 타이머 0을 1ms 주기로 관리
 * - 여러 태스크의 플래그를 일괄 관리
 * - ISR에서 플래그만 설정 (최소 오버헤드)
 */

/* 타이머 초기화 */
void Timer_Init(void);

/* 타이머 종료 */
void Timer_Deinit(void);

/* 각 태스크 플래그 확인 함수 */
bool_t Timer_IsMotorProcessFlagSet(void);  /* 1ms: 모터 스텝 처리 */
bool_t Timer_IsBlynkRunFlagSet(void);      /* 5ms: Blynk 실행 */
bool_t Timer_IsSystemStateFlagSet(void);   /* 10ms: 시스템 상태 머신 */
bool_t Timer_IsWiFiReconnectFlagSet(void); /* 1000ms: WiFi 재연결 */

#endif
