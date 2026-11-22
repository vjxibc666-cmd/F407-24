#ifndef __UART_DEBUG_H
#define __UART_DEBUG_H

#include "main.h"
#include <stdio.h>  // 引入标准输入输出库，为了使用 printf / sprintf

/*
 * 调试串口：USART1，PA9=TX / PA10=RX，115200 8N1
 * 注意 PA10 在原 MSPM0 板子上是 TX，这里是 RX，旧线束必须对调。
 */

// 基础发送函数声明
void UART_SendChar(char c);
void UART_SendString(char *str);
void UART_SendArray(uint8_t *array, uint16_t length);
int fputc(int ch, FILE *stream);

#endif /* __UART_DEBUG_H */
