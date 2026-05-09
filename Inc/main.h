/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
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
#include "stm32h7xx_hal.h"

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

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define TOUCH_RST_Pin GPIO_PIN_8
#define TOUCH_RST_GPIO_Port GPIOI
#define SOFT_IIC2_SCL_Pin GPIO_PIN_4
#define SOFT_IIC2_SCL_GPIO_Port GPIOH
#define SOFT_IIC2_SDA_Pin GPIO_PIN_5
#define SOFT_IIC2_SDA_GPIO_Port GPIOH
#define LED1_Pin GPIO_PIN_0
#define LED1_GPIO_Port GPIOB
#define SOFT_IIC0_TOUCH_SCL_Pin GPIO_PIN_6
#define SOFT_IIC0_TOUCH_SCL_GPIO_Port GPIOH
#define TOUCH_INT_Pin GPIO_PIN_7
#define TOUCH_INT_GPIO_Port GPIOH
#define PCF8574_INT_Pin GPIO_PIN_12
#define PCF8574_INT_GPIO_Port GPIOB
#define PCF8574_INT_EXTI_IRQn EXTI15_10_IRQn
#define SOFT_IIC0_TOUCH_SDA_Pin GPIO_PIN_3
#define SOFT_IIC0_TOUCH_SDA_GPIO_Port GPIOI
#define NANDFLASH_NWAIT_Pin GPIO_PIN_6
#define NANDFLASH_NWAIT_GPIO_Port GPIOD
#define NANDFLASH_NWAIT_EXTI_IRQn EXTI9_5_IRQn
#define LCD_BL_Pin GPIO_PIN_5
#define LCD_BL_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
