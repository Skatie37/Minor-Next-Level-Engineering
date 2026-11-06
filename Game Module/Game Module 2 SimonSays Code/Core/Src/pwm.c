/*
 * pwm.c
 *
 *  Created on: 30 aug 2026
 *      Author: A_Wil
 */



#include <stdint.h>
#include <stdbool.h>
#include "pwm.h"


//TODO header maken
void pwm_init(TIM_HandleTypeDef *htim)
{

	TIM_OC_InitTypeDef sConfigOC = {0};
	sConfigOC.OCMode = TIM_OCMODE_PWM1;
	sConfigOC.Pulse = 5000;
	sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
	sConfigOC.OCNPolarity = TIM_OCNPOLARITY_HIGH;
	sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
	sConfigOC.OCIdleState = TIM_OCIDLESTATE_RESET;
	sConfigOC.OCNIdleState = TIM_OCNIDLESTATE_RESET;

	htim->Init.Prescaler = PWM_PRESCALER - 1;
	htim->Init.Period = 1000 - 1;

//	//Configure timer for pwm 1
	HAL_TIM_Base_Init(htim);
	HAL_TIM_PWM_ConfigChannel(htim, &sConfigOC, TIM_CHANNEL_1);
	HAL_TIM_PWM_Start(htim, TIM_CHANNEL_1);
	htim->Instance->CCR1 = 0;

	//Configure timer for pwm 2


	HAL_TIM_PWM_ConfigChannel(htim, &sConfigOC, TIM_CHANNEL_2);
	HAL_TIM_PWM_Start(htim, TIM_CHANNEL_2);
	htim->Instance->CCR2 = 0;

//	//Configure timer for pwm 3
	HAL_TIM_PWM_ConfigChannel(htim, &sConfigOC, TIM_CHANNEL_3);
	HAL_TIM_PWM_Start(htim, TIM_CHANNEL_3);
	htim->Instance->CCR3 = 0;

	//	//Configure timer for pwm 3
	HAL_TIM_PWM_ConfigChannel(htim, &sConfigOC, TIM_CHANNEL_4);
	HAL_TIM_PWM_Start(htim, TIM_CHANNEL_4);
	htim->Instance->CCR4 = 0;

//	//Configure timer for pwm 4
//	HTIM.Init.Prescaler = 168;
//	HTIM.Init.Period = 20000;
//	HAL_TIM_Base_Init(&HTIM);
//	HAL_TIM_PWM_ConfigChannel(&HTIM, &sConfigOC, TIM_CHANNEL_4);
//	HAL_TIM_PWM_Start(&HTIM, TIM_CHANNEL_4);


}


//TODO not used for game module Maze, using only dutycycle function
/*!**********************************************************************************
 * @fn		pwm_set(TIM_HandleTypeDef *htim, uint16_t channel, uint32_t frequency, float dutycycle)
 *
 * @brief	Sets the duty cycle and dutycycle of the chosen channel
 *
 * @note
 *
 * @param	htim:		timer handle
 *
 * @param	channel:	timer channels available:
 * 						TIM_CHANNEL_1
 * 						TIM_CHANNEL_2
 * 						TIM_CHANNEL_3
 * 						TIM_CHANNEL_4
 *
 * @param	frequency	sets the frequency
 *
 * @param	frequency	sets the dutycycle (input between 0 and 1)
 *
 * @return 	NULL
 *
 ************************************************************************************/

void pwm_set(TIM_HandleTypeDef *htim, uint32_t channel, uint32_t frequency, float dutycycle)
{
    // Clamp dutycycle
    if (dutycycle < 0.0f)
    	dutycycle = 0.0f;
    else if (dutycycle > 1.0f)
    	dutycycle = 1.0f;

    // Find prescaler so ARR(period) fits in timer resolution
    uint32_t max_period = 0xFFFF;

    uint32_t prescaler = 1;
    uint32_t period = PWM_CLOCK_FREQ / frequency;

    while (period > max_period)
    {
        prescaler++;
        period = PWM_CLOCK_FREQ / (frequency * prescaler);
    }

    // Apply prescaler
    htim->Instance->PSC = prescaler - 1;

    // Apply ARR
    htim->Instance->ARR = period - 1;

    // Compute CCR
    uint32_t ccr = (uint32_t)((period - 1) * dutycycle);

    // Write CCR to correct channel
    switch(channel)
    {
        case TIM_CHANNEL_1: htim->Instance->CCR1 = ccr; break;
        case TIM_CHANNEL_2: htim->Instance->CCR2 = ccr; break;
        case TIM_CHANNEL_3: htim->Instance->CCR3 = ccr; break;
        case TIM_CHANNEL_4: htim->Instance->CCR4 = ccr; break;
    }
}


/*!**********************************************************************************
 * @fn		pwm_set_dutycycle(TIM_HandleTypeDef *htim, uint16_t channel, float dutycycle)
 *
 * @brief	Sets the duty cycle and dutycycle of the chosen channel
 *
 * @note
 *
 * @param	htim:		timer handle
 *
 * @param	channel:	timer channels available:
 * 						TIM_CHANNEL_1
 * 						TIM_CHANNEL_2
 * 						TIM_CHANNEL_3
 * 						TIM_CHANNEL_4
 *
 * @param	frequency	sets the dutycycle (input between 0 and 100)
 *
 * @return 	NULL
 *
 ************************************************************************************/

void pwm_set_dutycycle(TIM_HandleTypeDef *htim, uint16_t channel, float dutycycle)
{
	//clamp duty cycle (between 0 and 100) //TODO maybe return an error invalid inut
	if(dutycycle > 100)
		dutycycle = 100;

	//duty cycle factor
	float dc_factor = dutycycle / 100.0;
	// extract timer period from Auto Reload Register
	uint16_t period = htim->Instance->ARR;



	uint32_t ccr = (uint32_t)((period - 1) * dc_factor);


	// Write CCR to channel 1-4
	switch(channel)
	{
	   case TIM_CHANNEL_1: htim->Instance->CCR1 = ccr; break;
	   case TIM_CHANNEL_2: htim->Instance->CCR2 = ccr; break;
	   case TIM_CHANNEL_3: htim->Instance->CCR3 = ccr; break;
	   case TIM_CHANNEL_4: htim->Instance->CCR4 = ccr; break;
	}
}
