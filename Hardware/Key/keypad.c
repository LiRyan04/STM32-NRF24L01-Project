#include "keypad.h"
#include "Buzzer/buzzer.h"

// 引脚定义
GPIO_TypeDef* COL_PORT[3] = {GPIOA, GPIOA, GPIOA};
uint16_t      COL_PIN[3]  = {GPIO_PIN_2, GPIO_PIN_1, GPIO_PIN_0};

GPIO_TypeDef* ROW_PORT[4] = {GPIOB, GPIOB, GPIOB, GPIOA};
uint16_t      ROW_PIN[4]  = {GPIO_PIN_5, GPIO_PIN_4, GPIO_PIN_3, GPIO_PIN_15};

// 键盘映射
static const char keymap[4][3] = {
    {'1','2','3'},
    {'4','5','6'},
    {'7','8','9'},
    {'*','0','#'}
};

// 按键状态
static char lastKey = 0;
static char stableKey = 0;
static uint8_t debounceCnt = 0;

// 按键输出
static char pressedKey = 0;   // 当前按下键
static char releasedKey = 0;  // 松开时键值

// 扫描任务
void Keypad_ScanTask(void)
{
    char curKey = 0;

    // 扫描矩阵键盘
    for(int col=0; col<3; col++)
    {
        for(int i=0; i<3; i++)
            HAL_GPIO_WritePin(COL_PORT[i], COL_PIN[i], GPIO_PIN_SET);

        HAL_GPIO_WritePin(COL_PORT[col], COL_PIN[col], GPIO_PIN_RESET);

        for(int row=0; row<4; row++)
        {
            if(HAL_GPIO_ReadPin(ROW_PORT[row], ROW_PIN[row]) == GPIO_PIN_RESET)
                curKey = keymap[row][col];
        }
    }

    // 消抖
    if(curKey == lastKey)
    {
        if(debounceCnt < 3) debounceCnt++;
    }
    else
    {
        debounceCnt = 0;
    }
    lastKey = curKey;

    // 状态切换
    if(debounceCnt >= 3 && stableKey != curKey)
    {
        // 松开事件
        if(stableKey != 0 && curKey == 0)
        {
            releasedKey = stableKey;  // 保存松开键
            pressedKey = 0;           // 按下状态清空
            Buzzer_Off();
        }
        else if(curKey != 0) // 按下事件
        {
            pressedKey = curKey;
            Buzzer_On(Buzzer_GetTone(curKey));
        }

        stableKey = curKey;
    }
}

// 获取当前按下键
char Keypad_GetPressedKey(void)
{
    return pressedKey;
}

// 获取松开键值（单次触发）
char Keypad_GetReleasedKey(void)
{
    char k = releasedKey;
    releasedKey = 0;
    return k;
}
