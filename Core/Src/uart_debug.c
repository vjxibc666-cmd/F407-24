#include "uart_debug.h"

extern UART_HandleTypeDef huart1;

/* 单字节发送超时（ms）：115200 下一个字节约 87us，10ms 余量极大 */
#define UART_TX_TIMEOUT_MS  10U

/**
 * @brief  发送单个字符
 * @param  c: 要发送的字符
 */
void UART_SendChar(char c)
{
    uint8_t b = (uint8_t)c;
    HAL_UART_Transmit(&huart1, &b, 1U, UART_TX_TIMEOUT_MS);
}

/**
 * @brief  发送字符串
 * @param  str: 字符串首地址 (必须以 '\0' 结尾)
 */
void UART_SendString(char *str)
{
    while (*str != '\0')
    {
        UART_SendChar(*str);
        str++;
    }
}

/**
 * @brief  发送十六进制数组（用来传纯数据、协议包）
 * @param  array: 数组首地址
 * @param  length: 发送长度
 */
void UART_SendArray(uint8_t *array, uint16_t length)
{
    /* 一次整包发完，比逐字节快很多；超时按 1ms/字节 给足 */
    HAL_UART_Transmit(&huart1, array, length, (uint32_t)length + UART_TX_TIMEOUT_MS);
}

/**
 * @brief  printf 重定向到 USART1
 * @note   若要使用 printf，Keil 里请勾选 Options → Target → Use MicroLIB
 */
int fputc(int ch, FILE *stream)
{
    uint8_t b = (uint8_t)ch;
    HAL_UART_Transmit(&huart1, &b, 1U, UART_TX_TIMEOUT_MS);
    return ch;
}
