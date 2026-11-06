/*
 * shift_register.h
 *
 *  Created on: 24 sep 2026
 *      Author: A_Wil
 */

#ifndef INC_SS_DISPLAY_H_
#define INC_SS_DISPLAY_H_

#include <main.h>
#include <stdbool.h>



//settings
#define SS_SPI											SPI1
#define SS_TIM											TIM3


#define NUMBER_0										0xC0
#define NUMBER_1										0xF9
#define NUMBER_2										0xA4
#define NUMBER_3										0xB0
#define NUMBER_4										0x99
#define NUMBER_5										0x92
#define NUMBER_6										0x82
#define NUMBER_7										0xF8
#define NUMBER_8										0x80
#define NUMBER_9										0x90
#define DOT												0x7F


void SS_set_number(uint8_t number, bool show_dot, uint8_t set_digit);
void SS_set_numbers(uint16_t number, uint8_t show_dot);

#endif /* INC_SS_DISPLAY_H_ */
