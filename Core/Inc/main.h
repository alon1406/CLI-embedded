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
#include "stm32l5xx_hal.h"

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
#define LED6_Pin GPIO_PIN_8
#define LED6_GPIO_Port GPIOF
#define SEG7_F_Pin GPIO_PIN_11
#define SEG7_F_GPIO_Port GPIOF
#define SEG7_G_Pin GPIO_PIN_12
#define SEG7_G_GPIO_Port GPIOF
#define SEG7_D_Pin GPIO_PIN_13
#define SEG7_D_GPIO_Port GPIOF
#define SEG7_E_Pin GPIO_PIN_15
#define SEG7_E_GPIO_Port GPIOF
#define RGB_R_Pin GPIO_PIN_10
#define RGB_R_GPIO_Port GPIOD
#define SEG7_B_Pin GPIO_PIN_4
#define SEG7_B_GPIO_Port GPIOG
#define LPUART1_TX_Pin GPIO_PIN_7
#define LPUART1_TX_GPIO_Port GPIOG
#define LPUART1_RX_Pin GPIO_PIN_8
#define LPUART1_RX_GPIO_Port GPIOG
#define KEY1_Pin GPIO_PIN_9
#define KEY1_GPIO_Port GPIOC
#define KEY1_EXTI_IRQn EXTI9_IRQn
#define SEG7_A_Pin GPIO_PIN_14
#define SEG7_A_GPIO_Port GPIOG
#define SEG7_C_Pin GPIO_PIN_0
#define SEG7_C_GPIO_Port GPIOE

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
