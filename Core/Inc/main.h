/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

void HAL_TIM_MspPostInit(TIM_HandleTypeDef *htim);

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define XUNJI_A10_Pin GPIO_PIN_2
#define XUNJI_A10_GPIO_Port GPIOE
#define XUNJI_A9_Pin GPIO_PIN_3
#define XUNJI_A9_GPIO_Port GPIOE
#define XUNJI_A8_Pin GPIO_PIN_4
#define XUNJI_A8_GPIO_Port GPIOE
#define XUNJI_A7_Pin GPIO_PIN_5
#define XUNJI_A7_GPIO_Port GPIOE
#define XUNJI_A6_Pin GPIO_PIN_6
#define XUNJI_A6_GPIO_Port GPIOE
#define XUNJI_A5_Pin GPIO_PIN_7
#define XUNJI_A5_GPIO_Port GPIOE
#define XUNJI_A4_Pin GPIO_PIN_8
#define XUNJI_A4_GPIO_Port GPIOE
#define XUNJI_A3_Pin GPIO_PIN_9
#define XUNJI_A3_GPIO_Port GPIOE
#define XUNJI_A2_Pin GPIO_PIN_10
#define XUNJI_A2_GPIO_Port GPIOE
#define XUNJI_A1_Pin GPIO_PIN_11
#define XUNJI_A1_GPIO_Port GPIOE
#define KEY1_Pin GPIO_PIN_12
#define KEY1_GPIO_Port GPIOE
#define KEY2_Pin GPIO_PIN_13
#define KEY2_GPIO_Port GPIOE
#define KEY3_Pin GPIO_PIN_14
#define KEY3_GPIO_Port GPIOE
#define KEY4_Pin GPIO_PIN_15
#define KEY4_GPIO_Port GPIOE
#define OLED_SCL_Pin GPIO_PIN_10
#define OLED_SCL_GPIO_Port GPIOB
#define OLED_SDA_Pin GPIO_PIN_11
#define OLED_SDA_GPIO_Port GPIOB
#define AIN1_Pin GPIO_PIN_0
#define AIN1_GPIO_Port GPIOD
#define AIN2_Pin GPIO_PIN_1
#define AIN2_GPIO_Port GPIOD
#define BIN1_Pin GPIO_PIN_2
#define BIN1_GPIO_Port GPIOD
#define BIN2_Pin GPIO_PIN_3
#define BIN2_GPIO_Port GPIOD
#define XUNJI_A12_Pin GPIO_PIN_0
#define XUNJI_A12_GPIO_Port GPIOE
#define XUNJI_A11_Pin GPIO_PIN_1
#define XUNJI_A11_GPIO_Port GPIOE

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
