#ifndef GLOBAL_TYPEDEF_H
#define GLOBAL_TYPEDEF_H

#include <stdint.h>
#include <Arduino.h>

/* 전역 공통 타입 */
typedef uint8_t bool_t;
typedef uint32_t tick_t;

#define TRUE 1U
#define FALSE 0U

/* 공통 에러 타입 */
typedef enum
{
  RET_OK = 0,
  RET_ERROR = 1,
  RET_BUSY = 2
} Ret_e;

/* 시스템 모드 타입 */
typedef enum
{
  SYSTEM_MODE_NORMAL = 0, /* 정상 동작 모드 */
  SYSTEM_MODE_SLEEP = 1,  /* 절전 모드 */
  SYSTEM_MODE_ERROR = 2   /* 에러 모드 */
} System_Mode_e;

#endif