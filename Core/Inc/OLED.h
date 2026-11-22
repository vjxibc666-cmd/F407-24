#ifndef __OLED_H
#define __OLED_H

#include <stdint.h>

/*
 * SSD1306 OLED 驱动（软件 I2C）
 *
 * 引脚：PB10 = SCL，PB11 = SDA
 *       由 CubeMX 的 MX_GPIO_Init() 配置成 推挽输出 / High speed / 初始高电平，
 *       PB10/PB11 不带 ADC 功能，属 FT 脚，模块 5V 供电也安全。
 *
 * 注意：只有写、不判应答（SSD1306 的 SDA 是纯输入，不拉低 ACK），
 *       所以推挽输出即可，不需要开漏 + 外部上拉。
 */

void OLED_Init(void);
void OLED_Clear(void);
void OLED_ShowChar(uint8_t Line, uint8_t Column, char Char);
void OLED_ShowString(uint8_t Line, uint8_t Column, char *String);
void OLED_ShowNum(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length);
void OLED_ShowSignedNum(uint8_t Line, uint8_t Column, int32_t Number, uint8_t Length);
void OLED_ShowHexNum(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length);
void OLED_ShowBinNum(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length);

#endif /* __OLED_H */
