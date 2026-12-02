/*
 * mm_register.h
 *
 *  Created on: 2 dec 2026
 *      Author: A_Wil
 */

#ifndef INC_MM_REGISTER_H_
#define INC_MM_REGISTER_H_

#include "stdint.h"

#include <general_settings.h>

/*
 * TODO MOVE THESE TO GENERAL SETTINGS.H AFTER TESTING
 */

typedef struct
{
	uint8_t minutes;
	uint8_t seconds;
	uint16_t milliseconds;
} time_t;

typedef struct
{
	uint8_t red;
	uint8_t green;
	uint8_t blue;
} led_color_t;


/*************************************************************
 * GET, SET AND RESET FUNCTIONS
 ************************************************************/

//todo currently not used
//uint8_t mm_reg_get_dev_addr(void);
//void mm_reg_set_dev_addr(uint8_t dev_addr);
//void mm_reg_reset_dev_addr(void);


//todo currently not used
//uint16_t mm_reg_get_game_id(void);
//void mm_reg_set_game_id(uint16_t game_id);
//void mm_reg_reset_game_id(void);


//todo currently not used
//uint8_t mm_reg_get_err_code(void);
//void mm_reg_set_err_code(uint8_t error_code);
//void mm_reg_reset_err_code(void);


GAME_STATUS_t mm_reg_get_game_status(void);
void mm_reg_set_game_status(GAME_STATUS_t game_status);
void mm_reg_reset_game_status(void);


uint8_t mm_reg_get_game_status_strikes(void);
void mm_reg_set_game_status_strikes(uint8_t strikes);
void mm_reg_reset_game_status_strikes(void);


uint16_t mm_reg_get_level(void);
void mm_reg_set_level(uint16_t level);
void mm_reg_reset_level(void);


uint16_t mm_reg_get_start_time(void);
void mm_reg_set_start_time(uint16_t level);
void mm_reg_reset_start_time(void);


uint16_t mm_reg_get_power_3v3(void);
void mm_reg_set_power_3v3(uint16_t power_3v3);
void mm_reg_reset_power_3v3(void);


uint16_t mm_reg_get_power_5v(void);
void mm_reg_set_power_5v(uint16_t power_5v);
void mm_reg_reset_power_5v(void);


uint16_t mm_reg_get_conn_modules(void);
void mm_reg_set_conn_modules(uint16_t conn_modules);
void mm_reg_reset_conn_modules(void);


uint8_t mm_reg_get_game_module_id(uint8_t module_index);
void mm_reg_reset_game_module_id(uint8_t module_index);


uint8_t mm_reg_get_ss_time_status(void);
void mm_reg_set_ss_time_status(uint8_t status);
void mm_reg_reset_ss_time_status(void);


time_t mm_reg_get_ss_time(void);
void mm_reg_set_ss_time(time_t ss_time);
void mm_reg_reset_ss_time(void);


led_color_t mm_reg_get_external_led_color(void);
void mm_reg_set_external_led_color(led_color_t color);
void mm_reg_reset_external_led_color(void);


uint8_t mm_reg_get_external_led_difficulty(void);
void mm_reg_set_external_led_difficulty(uint8_t difficulty);
void mm_reg_reset_external_led_difficulty(void);


//TODO register to add
//uint8_t mm_reg_get_external_led_mode(void);
//void mm_reg_set_external_led_mode(uint8_t mode);
//void mm_reg_reset_external_led_mode(void);


uint8_t mm_reg_get_max_strikes(void);
void mm_reg_set_max_strikes(uint8_t max_strikes);
void mm_reg_reset_max_strikes(void);


uint16_t mm_reg_get_game_module_sub(uint8_t module_index);
void mm_reg_reset_game_module_sub(uint8_t module_index);


GAME_STATUS_t mm_reg_get_game_module_status(uint8_t module_index);
void mm_reg_set_game_module_status(uint8_t module_index, GAME_STATUS_t status);
void mm_reg_reset_game_module_status(uint8_t module_index);


uint8_t mm_reg_get_game_module_difficulty(uint8_t module_index);
void mm_reg_set_game_module_difficulty(uint8_t module_index, uint8_t difficulty);
void mm_reg_reset_game_module_difficulty(uint8_t module_index);


#endif /* INC_MM_REGISTER_H_ */
