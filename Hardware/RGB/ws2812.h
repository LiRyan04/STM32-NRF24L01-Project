#ifndef __WS2812_H
#define __WS2812_H

#include "stm32f1xx_hal.h"
#include <stdint.h>

/* ----------------- 用户配置 ----------------- */
#define LED_NUM         8       // LED 数量
#define DATA_LEN        24      // 每颗 LED 数据位数
#define WS2812_RST_NUM  100     // 复位占空周期数（>50us）
#define WS_H            55      // PWM 高电平 CCR（1）
#define WS_L            25      // PWM 高电平 CCR（0）
/* ------------------------------------------ */

extern TIM_HandleTypeDef htim1;

void WS2812_Init(void);
void WS2812_Set(uint16_t num, uint8_t R, uint8_t G, uint8_t B);
void WS2812_Refresh(void);
void HSV2RGB(uint16_t h, uint8_t s, uint8_t v, uint8_t *r, uint8_t *g, uint8_t *b);
void WS2812_Rainbow(void);

#endif
