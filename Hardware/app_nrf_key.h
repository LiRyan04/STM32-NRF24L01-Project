#ifndef __APP_NRF_KEY_H
#define __APP_NRF_KEY_H

#include <stdint.h>

// 菜单状态定义
typedef enum {MENU_IDLE, MENU_TX, MENU_RX} MenuState_t;

// 公共参数定义
#define MAX_DIGITS   32      // 输入缓冲区大小
#define RX_MAX_LINES 8       // 最大历史记录行数
#define RX_LINE_LEN  32      // 每行最大字符数

// 外部变量声明
extern MenuState_t menuState;     // 菜单状态
extern uint8_t inputLen;          // 输入缓冲区长度
extern uint8_t rxLineCount;       // 接收历史记录行数
extern char rxLines[RX_MAX_LINES][RX_LINE_LEN];  // 接收历史记录缓冲区

// 函数声明
void App_Menu_Init(void);
void App_Menu_Task(void);

void App_TXMode_Init(void);
void App_TXMode_Task(void);

void App_RXMode_Init(void);
void App_RXMode_Task(void);
void App_RX_Check(void);

#endif
