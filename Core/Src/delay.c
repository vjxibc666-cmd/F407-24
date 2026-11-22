#include "delay.h"

/* 1 us 对应多少个内核周期，delay_init() 里按实际主频算 */
static uint32_t s_cyc_per_us = 0;

/**
  * @brief  延时函数初始化
  * @note   必须在 SystemClock_Config() 之后调用，否则 SystemCoreClock 不对
  */
void delay_init(void)
{
    /* 打开 DWT（数据观察点与跟踪单元）的访问许可 */
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;

    /* 复位并启动周期计数器 */
    DWT->CYCCNT = 0;
    DWT->CTRL  |= DWT_CTRL_CYCCNTENA_Msk;

    /* 168 MHz -> 168 个周期 = 1 us */
    s_cyc_per_us = SystemCoreClock / 1000000U;
}

/**
  * @brief  微秒级延时
  * @param  us: 要延时的微秒数
  */
void delay_us(uint32_t us)
{
    uint32_t start;
    uint32_t ticks;

    if (us == 0U)
    {
        return;
    }
    if (s_cyc_per_us == 0U)   /* 防止没初始化就调用 */
    {
        delay_init();
    }

    ticks = us * s_cyc_per_us;
    start = DWT->CYCCNT;

    /* CYCCNT 是 volatile 的，循环不会被优化掉；无符号减法天然处理回绕 */
    while ((DWT->CYCCNT - start) < ticks)
    {
    }
}

/**
  * @brief  毫秒级延时
  * @param  ms: 要延时的毫秒数
  * @note   拆成 1 ms 循环，避免 us 过大时 ticks 溢出 32 位
  *         （168 MHz 下 us * 168 超过 0xFFFFFFFF 只需约 25.6 s，单片机里必须防）
  */
void delay_ms(uint32_t ms)
{
    while (ms--)
    {
        delay_us(1000);
    }
}
