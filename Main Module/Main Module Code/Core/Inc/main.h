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
#define Button_3_Pin GPIO_PIN_13
#define Button_3_GPIO_Port GPIOC
#define Button_3_EXTI_IRQn EXTI4_15_IRQn
#define Button_2_Pin GPIO_PIN_14
#define Button_2_GPIO_Port GPIOC
#define Button_2_EXTI_IRQn EXTI4_15_IRQn
#define Button_4_Pin GPIO_PIN_15
#define Button_4_GPIO_Port GPIOC
#define Button_4_EXTI_IRQn EXTI4_15_IRQn
#define EN_5V_1_Pin GPIO_PIN_0
#define EN_5V_1_GPIO_Port GPIOF
#define EXTI_INT1_Pin GPIO_PIN_0
#define EXTI_INT1_GPIO_Port GPIOC
#define EXTI_INT1_EXTI_IRQn EXTI0_1_IRQn
#define EXTI_INT2_Pin GPIO_PIN_1
#define EXTI_INT2_GPIO_Port GPIOC
#define EXTI_INT2_EXTI_IRQn EXTI0_1_IRQn
#define EXTI_INT3_Pin GPIO_PIN_2
#define EXTI_INT3_GPIO_Port GPIOC
#define EXTI_INT3_EXTI_IRQn EXTI2_3_IRQn
#define EXTI_INT4_Pin GPIO_PIN_3
#define EXTI_INT4_GPIO_Port GPIOC
#define EXTI_INT4_EXTI_IRQn EXTI2_3_IRQn
#define EN_3V3_2_Pin GPIO_PIN_0
#define EN_3V3_2_GPIO_Port GPIOA
#define EN_5V_2_Pin GPIO_PIN_1
#define EN_5V_2_GPIO_Port GPIOA
#define Buzzer_PWM_Pin GPIO_PIN_2
#define Buzzer_PWM_GPIO_Port GPIOA
#define Batt_Voltage_ADC_Pin GPIO_PIN_3
#define Batt_Voltage_ADC_GPIO_Port GPIOA
#define Batt_Voltage_ADC_EN_Pin GPIO_PIN_4
#define Batt_Voltage_ADC_EN_GPIO_Port GPIOF
#define SS_RCLK_Pin GPIO_PIN_4
#define SS_RCLK_GPIO_Port GPIOA
#define SS_SRCLK_Pin GPIO_PIN_5
#define SS_SRCLK_GPIO_Port GPIOA
#define SS__OE_Pin GPIO_PIN_6
#define SS__OE_GPIO_Port GPIOA
#define SS_SER_Pin GPIO_PIN_7
#define SS_SER_GPIO_Port GPIOA
#define EXTI_INT5_Pin GPIO_PIN_4
#define EXTI_INT5_GPIO_Port GPIOC
#define EXTI_INT5_EXTI_IRQn EXTI4_15_IRQn
#define EXTI_INT11_Pin GPIO_PIN_5
#define EXTI_INT11_GPIO_Port GPIOC
#define EXTI_INT11_EXTI_IRQn EXTI4_15_IRQn
#define SS_CA1_Pin GPIO_PIN_0
#define SS_CA1_GPIO_Port GPIOB
#define SS_CA2_Pin GPIO_PIN_1
#define SS_CA2_GPIO_Port GPIOB
#define SS_CA3_Pin GPIO_PIN_2
#define SS_CA3_GPIO_Port GPIOB
#define SS_CA4_Pin GPIO_PIN_10
#define SS_CA4_GPIO_Port GPIOB
#define EN_5V_4_Pin GPIO_PIN_11
#define EN_5V_4_GPIO_Port GPIOB
#define EN_3V3_EN_Pin GPIO_PIN_12
#define EN_3V3_EN_GPIO_Port GPIOB
#define LCD_SPI2_SCK_Pin GPIO_PIN_13
#define LCD_SPI2_SCK_GPIO_Port GPIOB
#define LCD_SPI2_MISO_Pin GPIO_PIN_14
#define LCD_SPI2_MISO_GPIO_Port GPIOB
#define LCD_SPI2_MOSI_Pin GPIO_PIN_15
#define LCD_SPI2_MOSI_GPIO_Port GPIOB
#define EXTI_INT10_Pin GPIO_PIN_6
#define EXTI_INT10_GPIO_Port GPIOC
#define EXTI_INT10_EXTI_IRQn EXTI4_15_IRQn
#define EXTI_INT9_Pin GPIO_PIN_7
#define EXTI_INT9_GPIO_Port GPIOC
#define EXTI_INT9_EXTI_IRQn EXTI4_15_IRQn
#define EXTI_INT8_Pin GPIO_PIN_8
#define EXTI_INT8_GPIO_Port GPIOC
#define EXTI_INT8_EXTI_IRQn EXTI4_15_IRQn
#define EXTI_INT7_Pin GPIO_PIN_9
#define EXTI_INT7_GPIO_Port GPIOC
#define EXTI_INT7_EXTI_IRQn EXTI4_15_IRQn
#define RGBLED_PWM_B_Pin GPIO_PIN_8
#define RGBLED_PWM_B_GPIO_Port GPIOA
#define RGBLED_PWM_G_Pin GPIO_PIN_9
#define RGBLED_PWM_G_GPIO_Port GPIOA
#define RGBLED_PWM_R_Pin GPIO_PIN_10
#define RGBLED_PWM_R_GPIO_Port GPIOA
#define LCD_PWM_LED_Pin GPIO_PIN_11
#define LCD_PWM_LED_GPIO_Port GPIOA
#define SD_CS_Pin GPIO_PIN_12
#define SD_CS_GPIO_Port GPIOA
#define LCD_RESET_Pin GPIO_PIN_6
#define LCD_RESET_GPIO_Port GPIOF
#define Device_Power_EN_Pin GPIO_PIN_7
#define Device_Power_EN_GPIO_Port GPIOF
#define EN_5V_3_Pin GPIO_PIN_15
#define EN_5V_3_GPIO_Port GPIOA
#define EN_3V3_3_Pin GPIO_PIN_10
#define EN_3V3_3_GPIO_Port GPIOC
#define EN_3V3_3_EXTI_IRQn EXTI4_15_IRQn
#define EXTI_INT6_Pin GPIO_PIN_11
#define EXTI_INT6_GPIO_Port GPIOC
#define EXTI_INT6_EXTI_IRQn EXTI4_15_IRQn
#define Button_1_Pin GPIO_PIN_12
#define Button_1_GPIO_Port GPIOC
#define Button_1_EXTI_IRQn EXTI4_15_IRQn
#define LCD__DC_Pin GPIO_PIN_4
#define LCD__DC_GPIO_Port GPIOB
#define LCD__CS_Pin GPIO_PIN_5
#define LCD__CS_GPIO_Port GPIOB
#define User_LED_1_Pin GPIO_PIN_8
#define User_LED_1_GPIO_Port GPIOB
#define User_LED_2_Pin GPIO_PIN_9
#define User_LED_2_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
