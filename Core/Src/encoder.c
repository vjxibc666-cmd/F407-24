#include "encoder.h"

/*
 * 硬件正交解码版编码器测速/测距
 *
 *   左轮：TIM3_CH1/CH2 = PC6/PC7
 *   右轮：TIM4_CH1/CH2 = PD12/PD13
 *
 * 与原 MSPM0 版本的区别：不再用 GPIO 外部中断手工判相计数
 * （原方案每转 520 次中断），改成定时器硬件计数，
 * 每 10ms 只读一次 CNT 求差值，CPU 开销几乎为零。
 */

extern TIM_HandleTypeDef htim3;
extern TIM_HandleTypeDef htim4;

/* ================== 全局变量定义 ================== */
volatile int32_t encoderA_cnt = 0, encoderB_cnt = 0;
volatile int32_t total_pulse_A = 0, total_pulse_B = 0;

volatile float velocity_A = 0.0f, velocity_B = 0.0f;
volatile float distance_A = 0.0f, distance_B = 0.0f;

/* 上一次读到的计数值，用于求差值 */
static int16_t s_last3 = 0;
static int16_t s_last4 = 0;

/**
 * @brief  启动两路编码器定时器
 * @note   TIM_CHANNEL_ALL 不能省：只开 CH1 会变成单边沿 2 倍频，脉冲数凭空少一半
 */
void Encoder_Init(void)
{
    __HAL_TIM_SET_COUNTER(&htim3, 0);
    __HAL_TIM_SET_COUNTER(&htim4, 0);

    HAL_TIM_Encoder_Start(&htim3, TIM_CHANNEL_ALL);
    HAL_TIM_Encoder_Start(&htim4, TIM_CHANNEL_ALL);

    s_last3 = 0;
    s_last4 = 0;
}

/**
 * @brief  10ms 周期性更新：读 CNT → 求差值 → 算速度与里程
 */
void Encoder_Update(void)
{
    /* 16 位计数器比较：强转 int16_t，正向 65535→0 / 反向 0→65535 的回绕自动正确 */
    int16_t now3 = (int16_t)__HAL_TIM_GET_COUNTER(&htim3);
    int16_t now4 = (int16_t)__HAL_TIM_GET_COUNTER(&htim4);

    int16_t d3 = (int16_t)(now3 - s_last3);
    int16_t d4 = (int16_t)(now4 - s_last4);

    s_last3 = now3;
    s_last4 = now4;

    /* ---------------- 1. 采集脉冲 ---------------- */
    encoderA_cnt =  d3;
    encoderB_cnt = -d4;   /* 右轮反装，取负抵消（原工程 Get_Encoder_countB 的取负搬到这里） */

    /* ---------------- 2. 计算距离 ---------------- */
    total_pulse_A += encoderA_cnt;
    total_pulse_B += encoderB_cnt;

    /* 距离 = 总脉冲 * (轮子周长 / 转一圈的总脉冲) */
    distance_A = (float)total_pulse_A * (PI * WHEEL_DIAMETER_M / PULSE_PER_TURN);
    distance_B = (float)total_pulse_B * (PI * WHEEL_DIAMETER_M / PULSE_PER_TURN);

    /* ---------------- 3. 计算速度 ---------------- */
    /* 速度(m/s) = 10ms内位移 / 0.01秒 = 10ms内位移 * 100.0 */
    velocity_A = ((float)encoderA_cnt * (PI * WHEEL_DIAMETER_M / PULSE_PER_TURN)) * 100.0f;
    velocity_B = ((float)encoderB_cnt * (PI * WHEEL_DIAMETER_M / PULSE_PER_TURN)) * 100.0f;
}
