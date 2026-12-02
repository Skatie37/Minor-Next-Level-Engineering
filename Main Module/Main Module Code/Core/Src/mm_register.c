/*
 * mm_register.c
 *
 *  Created on: 2 dec 2026
 *      Author: A_Wil
 */


#include "string.h"

#include <mm_register.h>


/***************************************
 * TODO LIST
 * FUNCTIONS TO ADD SEPERATED INTO TWO SECTIONS
 * - SET, GET, RESET
 * - READ, WRITE
 * - READ_IT, WRITE_IT
 *
 * set, get and reset only interact with the registers
 * read and write use blocking i2c to read and write to and from the gm
 * read_it and write_it use non-blocking i2c to read and write to and from the gm
 *
 * naming conventions are as follows:
 *
 * mm_reg_set_mm_status();
 *
 * mm_reg in the main module register
 * gm_reg in the game module register
 *
 * set, get, reset, read or write
 *
 * mm or gm, depending on what module the data is associated to.
 *
 * status is the register name (what is going to be set, get, reset, read or written).
 *
 * the functions are sorted from lowest register address to highest register address.
 *
 *
 ***************************************/



//TODO move this to this library, to be exclusively available from this library and maybe also the i2c lib
extern Data_Structure_MainModule_TypeDef main_module_data;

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


uint8_t mm_reg_get_max_strikes(void)
{
	uint8_t *app_data = (uint8_t *)&main_module_data;

	return app_data[MM_MAX_STRIKES_REG];
}

void mm_reg_set_max_strikes(uint8_t max_strikes)
{
	uint8_t *app_data = (uint8_t *)&main_module_data;

	app_data[MM_MAX_STRIKES_REG] = max_strikes;
}

void mm_reg_reset_max_strikes(void)
{
	uint8_t *app_data = (uint8_t *)&main_module_data;
	//reset max strikes register.
	memset(&app_data[MM_MAX_STRIKES_REG], MM_MAX_STRIKES_DEFAULT, MM_MAX_STRIKES_SIZE);
}



uint16_t mm_reg_get_game_module_sub(uint8_t module_index);
void mm_reg_reset_game_module_sub(uint8_t module_index);


GAME_STATUS_t mm_reg_get_game_module_status(uint8_t module_index);
void mm_reg_set_game_module_status(uint8_t module_index, GAME_STATUS_t status);
void mm_reg_reset_game_module_status(uint8_t module_index);


uint8_t mm_reg_get_game_module_difficulty(uint8_t module_index);
void mm_reg_set_game_module_difficulty(uint8_t module_index, uint8_t difficulty);
void mm_reg_reset_game_module_difficulty(uint8_t module_index);





/*************************************************************
 * READ AND WRITE FUNCTIONS
 ************************************************************/
