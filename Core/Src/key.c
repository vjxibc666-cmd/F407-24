#include "key.h"

/* 消抖：10ms 进一次，2 次 = 20ms */
#define KEY_DEBOUNCE_TICKS  2

typedef struct {
    GPIO_TypeDef *port;
    uint16_t      pin;
} KeyHw_t;

/* 与 main.h 中 KEY1~KEY4 宏对应：PE12 / PE13 / PE14 / PE15，内部上拉 */
static const KeyHw_t s_key_hw[KEY_COUNT] = {
    { KEY1_GPIO_Port, KEY1_Pin },
    { KEY2_GPIO_Port, KEY2_Pin },
    { KEY3_GPIO_Port, KEY3_Pin },
    { KEY4_GPIO_Port, KEY4_Pin },
};

static uint8_t s_count[KEY_COUNT];
static bool    s_flag[KEY_COUNT];

void Key_Init(void)
{
    for (int i = 0; i < KEY_COUNT; i++) {
        s_count[i] = 0;
        s_flag[i]  = false;
    }
}

/**
 * 低电平有效（上拉，按下接地）。
 * 仅在“按下沿”置位一次，长按不重复触发；松手后清计数，可再按。
 */
static void Key_ScanOne(KeyId_t id)
{
    bool pressed = (HAL_GPIO_ReadPin(s_key_hw[id].port, s_key_hw[id].pin) == GPIO_PIN_RESET);

    if (pressed) {
        if (s_count[id] < KEY_DEBOUNCE_TICKS) {
            s_count[id]++;
            if (s_count[id] == KEY_DEBOUNCE_TICKS) {
                s_flag[id] = true;
            }
        }
    } else {
        s_count[id] = 0;
    }
}

void Key_Update(void)
{
    for (int i = 0; i < KEY_COUNT; i++) {
        Key_ScanOne((KeyId_t)i);
    }
}

bool Key_GetPress(KeyId_t id)
{
    if (id >= KEY_COUNT) {
        return false;
    }
    if (s_flag[id]) {
        s_flag[id] = false;
        return true;
    }
    return false;
}
