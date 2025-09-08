#ifndef __BUZZER_H
#define __BUZZER_H

#include "main.h"
#include "tim.h"

// --------- 蜂鸣器控制接口 ----------
void Buzzer_On(uint16_t freq);
void Buzzer_Off(void);

// --------- 按键音调 ----------
uint16_t Buzzer_GetTone(char key);

// --------- 非阻塞播放 ----------
void Buzzer_PlayTune(void);
void Buzzer_PlayStartupMelody(void);
void Buzzer_TuneTask(void);

#endif /* __BUZZER_H */
