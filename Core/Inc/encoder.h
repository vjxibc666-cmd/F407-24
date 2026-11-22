#ifndef _ENCODER_H
#define _ENCODER_H

#include "main.h"

#define PI                  3.1415926f
#define WHEEL_DIAMETER_M    0.048f      /* 轮子直径 48mm = 0.048m */
#define ENCODER_RESOLUTION  13.0f       /* 编码器本身线数 */
#define GEAR_RATIO          20.0f       /* 减速比 1:20 */

/*
 * 倍频数：
 *   原 MSPM0 方案靠 GPIO 中断只数 A/B 的上升沿，实际 2 倍频；
 *   F407 改用 TIM3/TIM4 硬件正交解码（Encoder Mode TI1 and TI2），
 *   软件自动变 4 倍频，所以这里必须写 4.0。
 *   PULSE_PER_TURN 同步变成 1040，velocity/distance 的数值量级与原来一致，
 *   因此速度环 Kp、循迹参数都不用改。
 */
#define MULTIPLE            4.0f

/* 轮子转一圈的总脉冲数 = 13 * 20 * 4 = 1040 */
#define PULSE_PER_TURN      (ENCODER_RESOLUTION * GEAR_RATIO * MULTIPLE)

/* ================== 测速与测距外部变量声明 ================== */
extern volatile int32_t encoderA_cnt, encoderB_cnt;        /* 10ms内的脉冲数 */
extern volatile int32_t total_pulse_A, total_pulse_B;      /* 累计总脉冲数（测距用）*/

extern volatile float velocity_A, velocity_B;              /* 瞬时速度 (单位: m/s) */
extern volatile float distance_A, distance_B;              /* 累计位移 (单位: m) */

/* ================== 对外接口函数 ================== */
void Encoder_Init(void);      /* 启动 TIM3/TIM4 硬件正交解码，上电调一次 */
void Encoder_Update(void);    /* 周期性更新函数（放在10ms定时器中调用） */

#endif
