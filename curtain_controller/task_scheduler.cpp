#include "task_scheduler.h"

/*
 * Task Scheduler 구현
 * - millis() 기반 비블로킹 스케줄러
 * - 각 태스크를 지정된 주기로 실행
 */

/* 전역 태스크 배열 */
static Task_t g_tasks[MAX_TASKS];
static uint8_t g_task_count = 0;

/*
 * 스케줄러 초기화
 */
Ret_e TaskScheduler_Init(void)
{
    g_task_count = 0;

    /* 모든 태스크 슬롯 초기화 */
    for (uint8_t i = 0; i < MAX_TASKS; i++)
    {
        g_tasks[i].func = NULL;
        g_tasks[i].period_ms = 0;
        g_tasks[i].last_run_time = 0;
        g_tasks[i].enabled = FALSE;
    }

    Serial.println("[SCHEDULER] 초기화 완료");
    return RET_OK;
}

/*
 * 태스크 등록
 */
Ret_e TaskScheduler_Register(TaskFunc_t func,
                             uint32_t period_ms)
{
    /* 파라미터 검증 */
    if (func == NULL || period_ms == 0)
    {
        Serial.println("[SCHEDULER] 잘못된 파라미터!");
        return RET_ERROR;
    }

    /* 태스크 개수 초과 체크 */
    if (g_task_count >= MAX_TASKS)
    {
        Serial.println("[SCHEDULER] 태스크 개수 초과!");
        return RET_ERROR;
    }

    /* 태스크 등록 */
    g_tasks[g_task_count].func = func;
    g_tasks[g_task_count].period_ms = period_ms;
    g_tasks[g_task_count].last_run_time = millis();
    g_tasks[g_task_count].enabled = TRUE;

    g_task_count++;

    Serial.print("[SCHEDULER] 태스크 등록: #");
    Serial.print(g_task_count);
    Serial.print(", 주기: ");
    Serial.print(period_ms);
    Serial.println("ms");

    return RET_OK;
}

/*
 * 스케줄러 실행
 * - loop()에서 호출
 * - 각 태스크의 주기를 체크하여 실행
 */
void TaskScheduler_Run(void)
{
    uint32_t current_time = millis();

    /* 모든 등록된 태스크 순회 */
    for (uint8_t i = 0; i < g_task_count; i++)
    {
        /* 비활성화된 태스크는 스킵 */
        if (!g_tasks[i].enabled)
            continue;

        /* 주기 도달 시 태스크 실행 */
        if (current_time - g_tasks[i].last_run_time >= g_tasks[i].period_ms)
        {
            g_tasks[i].func();
            g_tasks[i].last_run_time = current_time;
        }
    }
}
