#ifndef __KEYPAD_H
#define __KEYPAD_H

#include "stm32f1xx_hal.h"
#include "Buzzer/buzzer.h"

// 初始化函数（可选）
void Keypad_Init(void);

// 扫描任务，每10ms调用一次
void Keypad_ScanTask(void);

// 获取当前按下键（实时状态）
char Keypad_GetPressedKey(void);

// 获取松开键值（单次触发）
char Keypad_GetReleasedKey(void);

#endif
