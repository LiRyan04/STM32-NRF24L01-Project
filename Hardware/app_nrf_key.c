#include "app_nrf_key.h"
#include "OLED/OLED.h"
#include "NRF24L01/NRF24L01.h"
#include "key/keypad.h"
#include "Buzzer/buzzer.h"
#include "string.h"

#define MAX_DIGITS   32
#define RX_MAX_LINES 8
#define RX_LINE_LEN  32

// 全局变量定义
MenuState_t menuState = MENU_IDLE;    // 菜单状态
uint8_t inputLen = 0;                 // 输入缓冲区长度
uint8_t rxLineCount = 0;              // 接收历史记录行数
char rxLines[RX_MAX_LINES][RX_LINE_LEN];  // 接收历史记录缓冲区

// 模块内部变量
static char inputBuffer[MAX_DIGITS];   // 通用输入缓冲区
static uint8_t rxBuffer[MAX_DIGITS];   // 接收临时缓冲区
static char lastKey = 0;               // 上一次按键值

// ---------------- 菜单 ----------------
void App_Menu_Init(void)
{
    menuState = MENU_IDLE;
    inputLen = 0;
    lastKey = 0;  // 重置按键状态
    
    // 清除按键状态
    Keypad_GetPressedKey();  // 清除当前按下的键
    Keypad_GetReleasedKey(); // 清除释放的键

    OLED_Clear();
    OLED_ShowString(0, 0, "NRF24L01 Menu", OLED_8X16);
    OLED_ShowString(0, 16, "1: TX Mode", OLED_8X16);
    OLED_ShowString(0, 32, "2: RX Mode", OLED_8X16);
		OLED_ShowString(88, 46, "BY:LRZ", OLED_6X8);
		OLED_ShowString(64, 54, "2200260212", OLED_6X8);
    OLED_Update();
}

void App_Menu_Task(void)
{
    Keypad_ScanTask();   // 恢复按键扫描
    Keypad_ScanTask();  // 扫描按键
    
    char curKey = Keypad_GetPressedKey();
    char relKey = Keypad_GetReleasedKey();
    static char lastKey = 0;

    // 按键按下时播放按键音
    if(curKey != lastKey)
    {
        if(curKey)
        {
            Buzzer_On(Buzzer_GetTone(curKey));
        }
        else
        {
            Buzzer_Off();
        }
        lastKey = curKey;
    }

    // 按键释放时处理功能
    if(relKey && menuState == MENU_IDLE)
    {
        if(relKey == '1') { menuState = MENU_TX; App_TXMode_Init(); }
        if(relKey == '2') { menuState = MENU_RX; App_RXMode_Init(); }
    }

    // 调用不同模式任务（非阻塞）
    switch(menuState)
    {
        case MENU_TX: App_TXMode_Task(); break;
        case MENU_RX: App_RXMode_Task(); break;
        default: break;
    }
}

// ---------------- TX ----------------
void App_TXMode_Init(void)
{
    OLED_Clear();
    OLED_ShowString(0, 0, "TX Mode", OLED_8X16);
			OLED_ShowString(88, 46, "BY:LRZ", OLED_6X8);
		OLED_ShowString(64, 54, "2200260212", OLED_6X8);
    OLED_Update();
    inputLen = 0;
    
    // 清除按键状态
    lastKey = 0;
    Keypad_GetPressedKey();  // 清除当前按下的键
    Keypad_GetReleasedKey(); // 清除释放的键
}

void App_TXMode_Task(void)
{
    char curKey = Keypad_GetPressedKey();
    static char lastTXKey = 0;

    if(curKey && curKey != lastTXKey)
    {
        Buzzer_On(Buzzer_GetTone(curKey));

        if(curKey == '#') // 发送
        {
            if(inputLen > 0)
            {
                uint8_t txBuf[MAX_DIGITS] = {0};
                memcpy(txBuf, inputBuffer, inputLen);
                NRF24L01_Send(txBuf);

                OLED_Clear();
                OLED_ShowString(0, 0, "TX Mode", OLED_8X16);
                OLED_ShowString(0, 16, "Sent:", OLED_8X16);
								OLED_ShowString(88, 46, "BY:LRZ", OLED_6X8);
								OLED_ShowString(64, 54, "2200260212", OLED_6X8);
                for(uint8_t i=0; i<inputLen; i++)
                    OLED_ShowChar(40 + i*8, 16, inputBuffer[i], OLED_8X16);
                OLED_Update();

                inputLen = 0;
                Buzzer_PlayTune(); // 提示音
            }
        }
        else if(curKey == '*') // 返回菜单
        {
            menuState = MENU_IDLE;
            App_Menu_Init();
        }
        else // 数字键输入
        {
            if(inputLen < MAX_DIGITS)
            {
                inputBuffer[inputLen++] = curKey;

                OLED_Clear();
                OLED_ShowString(0, 0, "TX Mode", OLED_8X16);
                OLED_ShowString(0, 16, "Input:", OLED_8X16);
								OLED_ShowString(88, 46, "BY:LRZ", OLED_6X8);
								OLED_ShowString(64, 54, "2200260212", OLED_6X8);
                for(uint8_t i=0; i<inputLen; i++)
                    OLED_ShowChar(48 + i*8, 16, inputBuffer[i], OLED_8X16);
                OLED_Update();
            }
        }
    }

    if(!curKey && lastTXKey) Buzzer_Off();
    lastTXKey = curKey;
}

// ---------------- RX ----------------
void App_RXMode_Init(void)
{
    OLED_Clear();
    OLED_ShowString(0, 0, "RX Mode", OLED_8X16);
		OLED_ShowString(88, 46, "BY:LRZ", OLED_6X8);
		OLED_ShowString(64, 54, "2200260212", OLED_6X8);
    OLED_Update();

    inputLen = 0;
    rxLineCount = 0;
    memset(rxLines, 0, sizeof(rxLines));
    
    // 确保NRF24L01处于接收模式
    uint8_t config = NRF24L01_R_Reg(NRF24L01_R_REGISTER + NRF24L01_CONFIG);
    config |= 0x01;  // 设置为接收模式
    NRF24L01_W_Reg(NRF24L01_W_REGISTER + NRF24L01_CONFIG, config);
    NRF24L01_CE_SET;  // 使能接收
    
    // 清空接收缓冲区
    NRF24L01_W_Reg(NRF24L01_FLUSH_RX, NRF24L01_NOP);
}

// 接收检查函数 - 在定时器中断中调用
void App_RX_Check(void)
{
    if(menuState != MENU_RX) return;  // 只在RX模式下检查

    // 接收逻辑
    if(NRF24L01_R_IRQ() == 0)
    {
        memset(rxBuffer, 0, MAX_DIGITS);
        NRF24L01_Receive(rxBuffer);

        // 插入历史记录最前面
        for(int i=RX_MAX_LINES-1; i>0; i--)
            memcpy(rxLines[i], rxLines[i-1], RX_LINE_LEN);

        memset(rxLines[0], 0, RX_LINE_LEN);
        strncpy(rxLines[0], (char*)rxBuffer, RX_LINE_LEN-1);

        if(rxLineCount < RX_MAX_LINES) rxLineCount++;

        // 更新显示
        OLED_Clear();
        OLED_ShowString(0, 0, "RX Mode", OLED_8X16);
				OLED_ShowString(88, 46, "BY:LRZ", OLED_6X8);
				OLED_ShowString(64, 54, "2200260212", OLED_6X8);
        for(uint8_t i=0; i<rxLineCount; i++)
        {
            if(strlen(rxLines[i]) > 0)
            {
                OLED_ShowString(0, 16 + i*16, rxLines[i], OLED_8X16);
            }
        }
        OLED_Update();
        
        // 发出短促提示音
        uint8_t config = NRF24L01_R_Reg(NRF24L01_R_REGISTER + NRF24L01_STATUS);
        if(config & 0x40) // 如果是RX_DR中断
        {

            // 清除RX_DR中断标志
            NRF24L01_W_Reg(NRF24L01_W_REGISTER + NRF24L01_STATUS, config);
        }
    }
}

// 不在主循环中处理按键，按键处理移至TIM3中断
void App_RXMode_Task(void)
{
    // 只检查工作模式
    if(menuState != MENU_RX) return;
}

