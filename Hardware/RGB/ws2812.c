#include "ws2812.h"
#include <math.h>

/* LED 数据缓冲区 */
uint16_t WS2812_RGB_Buff[LED_NUM * DATA_LEN + WS2812_RST_NUM] = {0};

/* ----------------- 单个 LED 设置 ----------------- */
void WS2812_Set(uint16_t num, uint8_t R, uint8_t G, uint8_t B)
{
    if(num >= LED_NUM) return; // 防止越界

    uint32_t indexx = num * DATA_LEN;
    for(uint8_t i = 0; i < 8; i++)
    {
        WS2812_RGB_Buff[indexx + i]       = (G & (1 << (7 - i))) ? WS_H : WS_L;
        WS2812_RGB_Buff[indexx + i + 8]   = (R & (1 << (7 - i))) ? WS_H : WS_L;
        WS2812_RGB_Buff[indexx + i + 16]  = (B & (1 << (7 - i))) ? WS_H : WS_L;
    }
}

/* ----------------- 刷新到 LED ----------------- */
void WS2812_Refresh(void)
{
    HAL_TIM_PWM_Stop_DMA(&htim1, TIM_CHANNEL_1);
    HAL_TIM_PWM_Start_DMA(&htim1,
                          TIM_CHANNEL_1,
                          (uint32_t*)WS2812_RGB_Buff,
                          LED_NUM * DATA_LEN + WS2812_RST_NUM);
}

/* ----------------- 初始化 ----------------- */
void WS2812_Init(void)
{
    for(uint16_t i = 0; i < LED_NUM; i++)
        WS2812_Set(i, 0, 0, 0); // 全部关灯
    WS2812_Refresh();
    HAL_Delay(1); // 给 LED 复位时间
}

/* ----------------- HSV 转 RGB ----------------- */
void HSV2RGB(uint16_t h, uint8_t s, uint8_t v, uint8_t *r, uint8_t *g, uint8_t *b)
{
    float H = h % 360;
    float S = s / 255.0f;
    float V = v / 255.0f;
    float C = V * S;
    float X = C * (1 - fabsf(fmodf(H / 60.0f, 2) - 1));
    float m = V - C;

    float R=0, G=0, B=0;
    if(H<60){ R=C; G=X; B=0; }
    else if(H<120){ R=X; G=C; B=0; }
    else if(H<180){ R=0; G=C; B=X; }
    else if(H<240){ R=0; G=X; B=C; }
    else if(H<300){ R=X; G=0; B=C; }
    else{ R=C; G=0; B=X; }

    *r = (uint8_t)((R+m)*255);
    *g = (uint8_t)((G+m)*255);
    *b = (uint8_t)((B+m)*255);
}

/* ----------------- 彩虹流光 ----------------- */
void WS2812_Rainbow(void)
{
    uint16_t hue = 0;

    while(1)
    {
        for(uint16_t i=0; i<LED_NUM; i++)
        {
            uint8_t r, g, b;
            uint16_t led_hue = (hue + i * (360 / LED_NUM)) % 360;
            HSV2RGB(led_hue, 255, 50, &r, &g, &b);
            WS2812_Set(i, r, g, b);
        }

        WS2812_Refresh();
        HAL_Delay(100);

        hue += 5;
        if(hue >= 360) hue = 0;
    }
}
