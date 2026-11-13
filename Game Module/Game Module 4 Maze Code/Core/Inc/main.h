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
#include "stm32f0xx_hal.h"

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
#define ADC_MOD_ID_Pin GPIO_PIN_7
#define ADC_MOD_ID_GPIO_Port GPIOA
#define I2C_SLAVE_INT_Pin GPIO_PIN_2
#define I2C_SLAVE_INT_GPIO_Port GPIOB
#define ADDR_LED_LS_Pin GPIO_PIN_13
#define ADDR_LED_LS_GPIO_Port GPIOB
#define LLS__OE_Pin GPIO_PIN_14
#define LLS__OE_GPIO_Port GPIOB
#define ADDR_LED_LLS_Pin GPIO_PIN_15
#define ADDR_LED_LLS_GPIO_Port GPIOB
#define Indicator_R_PWM_Pin GPIO_PIN_8
#define Indicator_R_PWM_GPIO_Port GPIOA
#define Indicator_B_PWM_Pin GPIO_PIN_9
#define Indicator_B_PWM_GPIO_Port GPIOA
#define Indicator_G_PWM_Pin GPIO_PIN_10
#define Indicator_G_PWM_GPIO_Port GPIOA
#define User_LED_2_Pin GPIO_PIN_6
#define User_LED_2_GPIO_Port GPIOF
#define User_LED_1_Pin GPIO_PIN_7
#define User_LED_1_GPIO_Port GPIOF
#define EXTI_Button_3_Pin GPIO_PIN_5
#define EXTI_Button_3_GPIO_Port GPIOB
#define EXTI_Button_3_EXTI_IRQn EXTI4_15_IRQn
#define EXTI_Button_2_Pin GPIO_PIN_6
#define EXTI_Button_2_GPIO_Port GPIOB
#define EXTI_Button_2_EXTI_IRQn EXTI4_15_IRQn
#define EXTI_Button_1_Pin GPIO_PIN_7
#define EXTI_Button_1_GPIO_Port GPIOB
#define EXTI_Button_1_EXTI_IRQn EXTI4_15_IRQn
#define EXTI_Button_4_Pin GPIO_PIN_8
#define EXTI_Button_4_GPIO_Port GPIOB
#define EXTI_Button_4_EXTI_IRQn EXTI4_15_IRQn

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
