/*
 * app_ss_timer.h
 *
 *  Created on: 16 nov 2026
 *      Author: A_Wil
 */

#ifndef INC_APPLICATION_APP_SS_DISPLAY_H_
#define INC_APPLICATION_APP_SS_DISPLAY_H_

#include <stdint.h>

void app_ss_display_update_ss_timer_do(void);
void app_ss_display_set_number(uint8_t number, uint8_t show_dot, uint8_t set_digit);
void app_ss_display_set_numbers(uint16_t number, uint8_t show_dot);
void app_ss_display_set_start_time(uint8_t minutes, uint8_t seconds);
void app_ss_display_reset_start_time(void);
void app_ss_display_start_timer(void);
void app_ss_display_stop_timer(void);
void app_ss_display_show(void);
void app_ss_display_hide(void);

#endif /* INC_APPLICATION_APP_SS_DISPLAY_H_ */
