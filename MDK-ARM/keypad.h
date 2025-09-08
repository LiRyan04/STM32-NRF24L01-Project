#ifndef _KEYPAD_H
#define _KEYPAD_H

#include "main.h"

// 键盘功能配置
void KeyPadConfig(void);

// 扫描任务（需要定时调用，建议10ms）
void Keypad_ScanTask(void);

// 获取当前按下的键
char Keypad_GetPressedKey(void);

// 获取刚松开的键
char Keypad_GetReleasedKey(void);

// 获取按键保持时间（单位：10ms）
uint16_t Keypad_GetHoldTime(void);

#endif