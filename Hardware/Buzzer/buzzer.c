#include "buzzer.h"

// --------- 基本蜂鸣器控制 ----------
void Buzzer_On(uint16_t freq)
{
    if(freq == 0) { Buzzer_Off(); return; }

    uint32_t timer_clk = HAL_RCC_GetPCLK2Freq() * 2; // TIM1挂在APB2
    uint32_t prescaler = 1;
    uint32_t period = 0;

    if(timer_clk / freq <= 65536)
    {
        period = timer_clk / freq - 1;
    }
    else
    {
        prescaler = (timer_clk / (freq * 65535)) + 1;
        period = timer_clk / (freq * prescaler) - 1;
    }

    __HAL_TIM_DISABLE(&htim1);
    htim1.Instance->PSC = prescaler - 1;
    htim1.Instance->ARR = period;
    htim1.Instance->CCR2 = period / 2;   // 占空比50%
    __HAL_TIM_ENABLE(&htim1);

    HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_2);
}

void Buzzer_Off(void)
{
    HAL_TIM_PWM_Stop(&htim1, TIM_CHANNEL_2);
}

// --------- DTMF 按键音表（近似单频版） ----------
static const char keymap[4][3] = {
    {'1','2','3'},
    {'4','5','6'},
    {'7','8','9'},
    {'*','0','#'}
};

// DTMF 实际是双频，这里用两个频率的平均值近似
static const uint16_t keyTone[4][3] = {
    {(697+1209)/2, (697+1336)/2, (697+1477)/2},   // 1 2 3
    {(770+1209)/2, (770+1336)/2, (770+1477)/2},   // 4 5 6
    {(852+1209)/2, (852+1336)/2, (852+1477)/2},   // 7 8 9
    {(941+1209)/2, (941+1336)/2, (941+1477)/2}    // * 0 #
};

uint16_t Buzzer_GetTone(char key)
{
    for(int r=0; r<4; r++)
        for(int c=0; c<3; c++)
            if(key == keymap[r][c])
                return keyTone[r][c];
    return 0;
}

// --------- 非阻塞播放状态 ----------
typedef struct {
    uint16_t freq;
    uint16_t duration;
} Note;

// 简单提示音
static const Note escTune[] = {
    {400, 50},{500,50},{600,50},{700,50},
    {800,50},{900,50},{1000,50}
};
#define ESC_TUNE_LEN (sizeof(escTune)/sizeof(Note))

// 开机旋律
static const Note startupTune[] = {
    {698, 177}, {1047, 177}, {932, 177}, {587, 364}, {932, 83},
    {1047, 83}, {1175, 83}, {1047, 83}, {932, 83}, {1047, 83},
    {698, 177}, {1047, 177}, {932, 177}, {587, 364}, {932, 83},
    {1047, 83}, {1175, 83}, {1047, 83}, {932, 83}, {1047, 83},
    {698, 177}, {1047, 177}, {932, 177}, {587, 364}
};
#define STARTUP_LEN (sizeof(startupTune)/sizeof(Note))

static uint8_t tune_index = 0;
static uint32_t tune_startTick = 0;
static uint8_t tune_playing = 0;
static const Note* tune_array = NULL;
static uint8_t tune_length = 0;

void Buzzer_PlayTune(void)
{
    tune_array = escTune;
    tune_length = ESC_TUNE_LEN;
    tune_index = 0;
    tune_playing = 1;
    tune_startTick = HAL_GetTick();
    Buzzer_On(tune_array[0].freq);
}

void Buzzer_PlayStartupMelody(void)
{
    tune_array = startupTune;
    tune_length = STARTUP_LEN;
    tune_index = 0;
    tune_playing = 1;
    tune_startTick = HAL_GetTick();
    Buzzer_On(tune_array[0].freq);
}

void Buzzer_TuneTask(void)
{
    if(!tune_playing) return;
    uint32_t now = HAL_GetTick();
    if(now - tune_startTick >= tune_array[tune_index].duration)
    {
        tune_index++;
        if(tune_index >= tune_length)
        {
            Buzzer_Off();
            tune_playing = 0;
        }
        else
        {
            Buzzer_On(tune_array[tune_index].freq);
            tune_startTick = now;
        }
    }
}
 