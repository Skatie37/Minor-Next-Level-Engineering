/*
 * adc.c
 *
 *  Created on: 25 nov 2026
 *      Author: A_Wil
 */


#include "stdint.h"

#include <main.h>
#include <adc.h>

//
//extern ADC_HandleTypeDef hadc;
//
//void adc_configure_channels(void)
//{
//    ADC_ChannelConfTypeDef sConfig = {0};
//
//    sConfig.Rank = ADC_RANK_CHANNEL_NUMBER;
//    sConfig.SamplingTime = ADC_SAMPLETIME_239CYCLES_5;
//
//    // Channel IN3
//    sConfig.Channel = ADC_CHANNEL_0;
//    HAL_ADC_ConfigChannel(&hadc, &sConfig);
//
////    // Channel IN4
////    sConfig.Channel = ADC_CHANNEL_4;
////    HAL_ADC_ConfigChannel(&hadc, &sConfig);
////
////    // Channel IN5
////    sConfig.Channel = ADC_CHANNEL_5;
////    HAL_ADC_ConfigChannel(&hadc, &sConfig);
//
//    // Channel IN7
////    sConfig.Channel = ADC_CHANNEL_7;
////    HAL_ADC_ConfigChannel(&hadc, &sConfig);
//}
//
//uint16_t ADC_IN3_Value;
//uint16_t ADC_IN4_Value;
//uint16_t ADC_IN5_Value;
//uint16_t ADC_IN7_Value;
//
HAL_StatusTypeDef adc_read_all(uint16_t *adc_val)
{
//    if (HAL_ADC_Start(&hadc) != HAL_OK)
//        return HAL_ERROR;
//
//    // IN3
//    if (HAL_ADC_PollForConversion(&hadc, 10) != HAL_OK)
//        goto error;
//
//    *adc_val = HAL_ADC_GetValue(&hadc);
//
////    // IN4
////    if (HAL_ADC_PollForConversion(&hadc, 10) != HAL_OK)
////        goto error;
////
////    ADC_IN4_Value = HAL_ADC_GetValue(&hadc);
////
////    // IN5
////    if (HAL_ADC_PollForConversion(&hadc, 10) != HAL_OK)
////        goto error;
////
////    ADC_IN5_Value = HAL_ADC_GetValue(&hadc);
////
////    // IN7
////    if (HAL_ADC_PollForConversion(&hadc, 10) != HAL_OK)
////        goto error;
////
////    *adc_val = HAL_ADC_GetValue(&hadc);
//
//    HAL_ADC_Stop(&hadc);
//
//    return HAL_OK;
//
//error:
//    HAL_ADC_Stop(&hadc);
//    return HAL_TIMEOUT;
}
