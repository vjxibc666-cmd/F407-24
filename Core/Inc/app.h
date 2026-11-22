#ifndef __APP_H
#define __APP_H

#include <stdint.h>
#include <stdbool.h>

/*
 * 应用层（原工程 empty.c 的主体逻辑）
 *
 * 调用位置（main.c 的 USER CODE 区）：
 *   USER CODE BEGIN 2   →  delay_init();  App_Init();
 *   USER CODE BEGIN 3   →  App_Loop();
 *
 * 前提：所有 MX_xxx_Init() 已由 CubeMX 在 main() 里调用过。
 */

void App_Init(void);   /* 外设启动 + PID/循迹初始化 + 陀螺仪零位采样，调用后即可进入主循环 */
void App_Loop(void);   /* 主循环体：按键启停、串口/OLED 显示。需在 while(1) 里反复调用 */

#endif /* __APP_H */
