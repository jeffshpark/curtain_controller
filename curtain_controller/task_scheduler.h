#ifndef TASK_SCHEDULER_H
#define TASK_SCHEDULER_H

#include "common.h"

/*
 * Task Scheduler
 * - Application Layer에서 사용
 * - millis() 기반 비블로킹 스케줄러
 */

/* 최대 태스크 개수 */
#define MAX_TASKS 8

/* 태스크 함수 포인터 타입 */
typedef void (*TaskFunc_t)(void);

/* 태스크 정보 구조체 */
typedef struct
{
    TaskFunc_t func;        /* 태스크 함수 포인터 */
    uint32_t period_ms;     /* 실행 주기 (ms) */
    uint32_t last_run_time; /* 마지막 실행 시간 (ms) */
    bool_t enabled;         /* 활성화 여부 */
} Task_t;

/* 스케줄러 초기화 */
Ret_e TaskScheduler_Init(void);

/* 태스크 등록 */
Ret_e TaskScheduler_Register(TaskFunc_t func,
                             uint32_t period_ms);

/* 스케줄러 실행 (loop()에서 호출) */
void TaskScheduler_Run(void);

#endif
