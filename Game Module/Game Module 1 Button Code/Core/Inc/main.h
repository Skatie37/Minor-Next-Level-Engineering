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
#define ADC_MOD_ID_Pin GPIO_PIN_0
#define ADC_MOD_ID_GPIO_Port GPIOA
#define ADDR_LED_LS_Pin GPIO_PIN_5
#define ADDR_LED_LS_GPIO_Port GPIOA
#define LLS__OE_Pin GPIO_PIN_6
#define LLS__OE_GPIO_Port GPIOA
#define ADDR_LED_SPI_DATA_Pin GPIO_PIN_7
#define ADDR_LED_SPI_DATA_GPIO_Port GPIOA
#define PWM_Indicator_R_Pin GPIO_PIN_8
#define PWM_Indicator_R_GPIO_Port GPIOA
#define PWM_Indicator_B_Pin GPIO_PIN_9
#define PWM_Indicator_B_GPIO_Port GPIOA
#define PWM_Indicator_G_Pin GPIO_PIN_10
#define PWM_Indicator_G_GPIO_Port GPIOA
#define User_LED_2_Pin GPIO_PIN_11
#define User_LED_2_GPIO_Port GPIOA
#define User_LED_1_Pin GPIO_PIN_12
#define User_LED_1_GPIO_Port GPIOA
#define EXTI_Button_Pin GPIO_PIN_3
#define EXTI_Button_GPIO_Port GPIOB
#define EXTI_Button_EXTI_IRQn EXTI2_3_IRQn
#define I2C_SLAVE_INT_Pin GPIO_PIN_8
#define I2C_SLAVE_INT_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
