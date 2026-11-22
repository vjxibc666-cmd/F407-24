#ifndef __DELAY_H
#define __DELAY_H

#include "main.h"   /* HAL 与 CMSIS 内核定义（DWT / CoreDebug / SystemCoreClock） */

/*
 * 基于 DWT->CYCCNT 的微秒级延时
 *
 * 说明：
 *   - 不再操作 SysTick，因为 HAL 的 1 ms 时基（uwTick / HAL_Delay）已经占用 SysTick，
 *     在原 MSPM0 工程里直接改写 SysTick->LOAD/CTRL 的做法会把 HAL_Delay 彻底卡死。
 *   - DWT 的周期计数器由 Cortex-M4 内核自带的调试跟踪单元提供，168 MHz 下 1 tick = 5.95 ns，
 *     32 位计数器约 25.6 s 回绕一次，用无符号减法比较可自动处理回绕。
 *   - 必须先调用 delay_init()，且要在 SystemClock_Config() 之后（否则 SystemCoreClock 还是 16 MHz）。
 */

void delay_init(void);
void delay_us(uint32_t us);
void delay_ms(uint32_t ms);

#endif /* __DELAY_H */
