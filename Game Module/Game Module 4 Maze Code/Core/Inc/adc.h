/*
 * adc.h
 *
 *  Created on: 25 nov 2026
 *      Author: A_Wil
 */

#ifndef INC_ADC_H_
#define INC_ADC_H_


void adc_configure_channels(void);
HAL_StatusTypeDef adc_read_all(uint16_t *adc_val);


#endif /* INC_ADC_H_ */
