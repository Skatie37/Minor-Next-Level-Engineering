/*
 * timer.h
 *
 *  Created on: May 17, 2024
 *      Author: A_Wil
 */

#ifndef INC_TIMER_H_
#define INC_TIMER_H_

#include <stdbool.h>
#include "stm32f4xx_hal.h"

/******************************************************************************
 * Defines
 *****************************************************************************/
/* timer flags */
#define T1MS						0x01															//!< 1ms detected
#define T2MS						0x02															//!< 2ms detected
#define T10MS						0x04															//!< 10ms detected
#define T20MS						0x08															//!< 20ms detected
#define T100MS						0x10															//!< 100ms detected
#define T1S							0x20															//!< 1sec detected
#define T1M							0x40															//!< 1min detected

/******************************************************************************
 * Global prototypes
 *****************************************************************************/
void				timer_init						(void);										// initialize timer
void				timer_do							(void);										// handle timer
bool				timer_is_flag					(uint8_t tflag);							// check if timer flag is set
void				tick_delay_ms					(volatile uint32_t ms);
void				tick_delay_10us					(volatile uint32_t us);


#endif /* INC_TIMER_H_ */
