#ifndef COMMON_H
#define COMMON_H

#include "global_typedef.h"

/* A4988 핀 정의 [1] */
#define STEP_PIN 19
#define DIR_PIN 18
#define ENABLE_PIN 21
#define SLEEP_PIN 22
#define RESET_PIN 23

/* 커튼 설정 */
#define CURTAIN_TOTAL_STEPS 5000U
#define CURTAIN_SPEED_US 1000U /* 1ms 주기 (Timer ISR 기반) */

/* WiFi 설정 */
#define WIFI_SSID "U+Net07F0"  // U+Net07F0     skyiptime75F9
#define WIFI_PASSWORD "#FB61FDG09" // #FB61FDG09    skylife5f9

/* Blynk 설정 */
#define BLYNK_TEMPLATE_ID "TMPL6Bmryx2rZ"
#define BLYNK_TEMPLATE_NAME "curtain controller"
#define BLYNK_AUTH_TOKEN "atl18MNEfrv-_gMpWSlG09_An75QGDrb"

/* Blynk Virtual Pin */
#define VPIN_OPEN V0       /* 정방향 회전 */
#define VPIN_CLOSE V1      /* 역방향 회전 */
#define VPIN_STATUS V3     /* 상태 표시 */
#define VPIN_TERMINAL V10  /* 터미널 로그 */

#endif