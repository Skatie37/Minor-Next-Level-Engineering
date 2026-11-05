/*
 * pwm.h
 *
 *  Created on: 30 aug 2026
 *      Author: A_Wil
 */

#ifndef INC_PWM_H_
#define INC_PWM_H_

#include "stm32f0xx_hal.h"

/*******************************************
 * SETTINGS
 *******************************************/
#define PWM_DEFAULT_DUTYCYCLE		50
#define PWM_DEFAULT_FREQUENCY		1
#define PWM_CLOCK_FREQ				48000000
#define PWM_PRESCALER				480									//set up PWM_PRESCALER so that PWM_CLOCK_FREQ / PWM_PRESCALER = 100.000

/***************************************************************
 * Global Prototypes
 ***************************************************************/
void pwm_init(TIM_HandleTypeDef *htim);
void pwm_freq_set(TIM_HandleTypeDef *htim, uint16_t pwm_channel, uint32_t frequency);
void pwm_set(TIM_HandleTypeDef *htim, uint32_t channel, uint32_t frequency, float dutycycle);
void pwm_set_dutycycle(TIM_HandleTypeDef *htim, uint16_t channel, float dutycycle);


#endif /* INC_PWM_H_ */
