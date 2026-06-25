#ifndef COMMON_H
#define COMMON_H

#include "global_typedef.h"

/* A4988 핀 정의 [1] */
#define STEP_PIN 19
#define DIR_PIN 18
#define ENABLE_PIN 27
#define SLEEP_PIN 26
#define RESET_PIN 25

/* 커튼 설정 */
#define CURTAIN_TOTAL_STEPS 10000U
#define CURTAIN_SPEED_US 500U

/* WiFi 설정 */
#define WIFI_SSID "WiFi이름"
#define WIFI_PASSWORD "WiFi비밀번호"

/* Blynk 설정 */
#define BLYNK_TEMPLATE_ID "TMPxxxxxxxxxx"
#define BLYNK_TEMPLATE_NAME "CurtainController"
#define BLYNK_AUTH_TOKEN "dummy_token_for_testing_xxxxxxxxxxxxxxxx"

/* Blynk Virtual Pin */
#define VPIN_OPEN V1
#define VPIN_CLOSE V2
#define VPIN_STATUS V3

#endif