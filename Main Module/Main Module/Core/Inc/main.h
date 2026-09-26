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
#include "stm32wbxx_hal.h"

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
#define GREEN_LED_Pin GPIO_PIN_8
#define GREEN_LED_GPIO_Port GPIOA
#define BLUE_LED_Pin GPIO_PIN_9
#define BLUE_LED_GPIO_Port GPIOA
#define USER_LED_Pin GPIO_PIN_4
#define USER_LED_GPIO_Port GPIOE
#define RED_LED_Pin GPIO_PIN_10
#define RED_LED_GPIO_Port GPIOA
#define SLAVE_1_INT_Pin GPIO_PIN_4
#define SLAVE_1_INT_GPIO_Port GPIOB
#define SLAVE_1_INT_EXTI_IRQn EXTI4_IRQn
#define BUTTON_Pin GPIO_PIN_5
#define BUTTON_GPIO_Port GPIOB
#define BUTTON_EXTI_IRQn EXTI9_5_IRQn
#define SLAVE_2_INT_Pin GPIO_PIN_6
#define SLAVE_2_INT_GPIO_Port GPIOB
#define SLAVE_2_INT_EXTI_IRQn EXTI9_5_IRQn
#define SLAVE_3_INT_Pin GPIO_PIN_7
#define SLAVE_3_INT_GPIO_Port GPIOB
#define SLAVE_3_INT_EXTI_IRQn EXTI9_5_IRQn

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
