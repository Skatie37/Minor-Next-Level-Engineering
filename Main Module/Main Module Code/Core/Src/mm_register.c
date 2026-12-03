/*
 * mm_register.c
 *
 *  Created on: 2 dec 2026
 *      Author: A_Wil
 */


#include "string.h"

#include <i2c_master.h>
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


static const uint8_t mm_dummy_addr_defaults[6] =
{
	MM_DUMMY_ADDR_1_DEFAULT,
	MM_DUMMY_ADDR_2_DEFAULT,
	MM_DUMMY_ADDR_3_DEFAULT,
	MM_DUMMY_ADDR_4_DEFAULT,
	MM_DUMMY_ADDR_5_DEFAULT,
	MM_DUMMY_ADDR_6_DEFAULT,
};

/************************************
 * LOCAL FUNCTION DEFINES
 *************************************/
static uint8_t get_dev_addr_from_mod_index(uint8_t module_index);

/************************************
 * LOCAL FUNCTIONS
 *************************************/
//function that returns the device address of a module based on its index position (0-10)
static uint8_t get_dev_addr_from_mod_index(uint8_t module_index)
{
	//TODO return error out of range
	if(module_index >= MAX_GAME_MODULES)
		return 0;

	return GAME_MODULE_1_DEV_ADDR + module_index;
}


/*************************************************************
 * GET, SET AND RESET FUNCTIONS
 ************************************************************/

uint8_t mm_reg_get_dev_addr(void)
{
	uint8_t *app_data = (uint8_t *)&main_module_data;

	return app_data[MM_DEV_ADDR_REG];
}

void mm_reg_set_dev_addr(uint8_t dev_addr)
{
	uint8_t *app_data = (uint8_t *)&main_module_data;

	app_data[MM_DEV_ADDR_REG] = dev_addr;
}

void mm_reg_reset_dev_addr(void)
{
	uint8_t *app_data = (uint8_t *)&main_module_data;

	app_data[MM_DEV_ADDR_REG] = MM_DEV_ADDR_DEFAULT;
}


//todo currently not used
//uint16_t mm_reg_get_game_id(void);
//void mm_reg_set_game_id(uint16_t game_id);
//void mm_reg_reset_game_id(void);


//todo currently not used
//uint8_t mm_reg_get_err_code(void);
//void mm_reg_set_err_code(uint8_t error_code);
//void mm_reg_reset_err_code(void);


GAME_STATUS_t mm_reg_get_game_status(void)
{
	uint8_t *app_data	= (uint8_t*)&main_module_data;

	return (GAME_STATUS_t)app_data[MM_GAME_STATUS_REG] & MM_GAME_STATUS_STATUS_MASK;
}

void mm_reg_set_game_status(GAME_STATUS_t game_status)
{
	uint8_t *app_data	= (uint8_t*)&main_module_data;

	app_data[MM_GAME_STATUS_REG] = (app_data[MM_GAME_STATUS_REG] & MM_GAME_STATUS_STRIKE_MASK) | (game_status & MM_GAME_STATUS_STATUS_MASK);
}


void mm_reg_reset_game_status(void)
{
	uint8_t *app_data = (uint8_t *)&main_module_data;

	//reset game status register.
	app_data[MM_GAME_STATUS_REG] =	(app_data[MM_GAME_STATUS_REG] & MM_GAME_STATUS_STRIKE_MASK) |
									(MM_GAME_STATUS_STATUS_DEFAULT & MM_GAME_STATUS_STATUS_MASK);
}


uint8_t mm_reg_get_game_status_strikes(void)
{
	uint8_t *app_data	= (uint8_t*)&main_module_data;

	return ((app_data[MM_GAME_STATUS_REG] & MM_GAME_STATUS_STRIKE_MASK) >> 4);
}


void mm_reg_set_game_status_strikes(uint8_t strikes)
{
	uint8_t *app_data	= (uint8_t*)&main_module_data;

	app_data[MM_GAME_STATUS_REG] =	((strikes << 4) & MM_GAME_STATUS_STRIKE_MASK) |
									(app_data[MM_GAME_STATUS_REG] & MM_GAME_STATUS_STATUS_MASK);
}


void mm_reg_reset_game_status_strikes(void)
{
	uint8_t *app_data = (uint8_t *)&main_module_data;

	//reset game status register.
	app_data[MM_GAME_STATUS_REG] =	(MM_GAME_STATUS_STRIKE_DEFAULT & MM_GAME_STATUS_STRIKE_MASK) |
									(app_data[MM_GAME_STATUS_REG] & MM_GAME_STATUS_STATUS_MASK);
}


uint16_t mm_reg_get_level(void)
{
	return MM_GET_U16(MM_LEVEL_REG);
}

void mm_reg_set_level(uint16_t level)
{
	MM_SET_U16(MM_LEVEL_REG, level);
}

void mm_reg_reset_level(void)
{
	MM_SET_U16(MM_LEVEL_REG, MM_LEVEL_DEFAULT);
}


timer_t mm_reg_get_start_time(void)
{
	uint8_t *app_data = (uint8_t *)&main_module_data;
	timer_t start_time = {0};

	start_time.minutes = app_data[MM_START_TIME_M_REG];
	start_time.seconds = app_data[MM_START_TIME_S_REG] & MM_START_TIME_S_MASK;

	return start_time;
}

void mm_reg_set_start_time(timer_t start_time)
{
	uint8_t *app_data = (uint8_t *)&main_module_data;

	// Guard seconds so it stays within 0..59
	if (start_time.seconds > 59)
		start_time.seconds = 59;

	// Set start time in Main Module registers
	app_data[MM_START_TIME_M_REG] = start_time.minutes;
	app_data[MM_START_TIME_S_REG] = start_time.seconds;
}

void mm_reg_reset_start_time(void)
{
	uint8_t *app_data = (uint8_t *)&main_module_data;

	// Set start time in Main Module registers
	app_data[MM_START_TIME_M_REG] = MM_START_TIME_M_DEFAULT;
	app_data[MM_START_TIME_S_REG] = MM_START_TIME_S_DEFAULT;
}



//todo remove these 3v3 and 5v
uint16_t mm_reg_get_power_3v3(void)
{
	return MM_GET_U16(MM_POWER_3V3_REG);
}

void mm_reg_set_power_3v3(uint16_t power_3v3)
{
	MM_SET_U16(MM_POWER_3V3_REG, power_3v3);
}

void mm_reg_reset_power_3v3(void)
{
	MM_SET_U16(MM_POWER_3V3_REG, MM_POWER_3V3_DEFAULT);
}


uint16_t mm_reg_get_power_5v(void)
{
	return MM_GET_U16(MM_POWER_5V_REG);
}

void mm_reg_set_power_5v(uint16_t power_5v)
{
	MM_SET_U16(MM_POWER_5V_REG, power_5v);
}

void mm_reg_reset_power_5v(void)
{
	MM_SET_U16(MM_POWER_5V_REG, MM_POWER_5V_DEFAULT);
}
//

uint16_t mm_reg_get_conn_modules(void)
{
	uint8_t *app_data	= (uint8_t*)&main_module_data;

	uint16_t connected_modules_mask_lsb = app_data[MM_CONN_MOD_REG];
	uint16_t connected_modules_mask_msb = app_data[MM_CONN_MOD_REG + 1];

	return (connected_modules_mask_msb << 8) | connected_modules_mask_lsb;
}

void mm_reg_set_conn_modules(uint16_t conn_modules)
{
	uint8_t *app_data	= (uint8_t*)&main_module_data;

	app_data[MM_CONN_MOD_REG]		= (uint8_t)conn_modules & 0xFF;
	app_data[MM_CONN_MOD_REG + 1]	= (uint8_t)(conn_modules >> 8);
}

void mm_reg_reset_conn_modules(void)
{
	uint8_t *app_data	= (uint8_t*)&main_module_data;

	app_data[MM_CONN_MOD_REG]		= MM_CONN_MOD_DEFAULT;
	app_data[MM_CONN_MOD_REG + 1]	= MM_CONN_MOD_DEFAULT;
}

uint16_t mm_reg_get_game_module_id(uint8_t module_index)
{
	if (module_index >= MAX_GAME_MODULES)
		return MM_GAME_MOD_ID_ERROR;

	uint8_t reg_addr = MM_GAME_MOD_1_ID_REG + (module_index * MM_GAME_MOD_ID_SIZE);
	return MM_GET_U16(reg_addr);
}

void mm_reg_reset_game_module_id(uint8_t module_index)
{
	if (module_index >= MAX_GAME_MODULES)
		return;

	uint8_t reg_addr = MM_GAME_MOD_1_ID_REG + (module_index * MM_GAME_MOD_ID_SIZE);
	MM_SET_U16(reg_addr, MM_GAME_MOD_ID_DEFAULT);
}


uint8_t mm_reg_get_ss_time_status(void)
{
	uint8_t *app_data = (uint8_t*)&main_module_data;

	return app_data[MM_SS_TIME_STATUS_REG];
}

uint8_t mm_reg_get_ss_time_status_active(void)
{
	uint8_t *app_data = (uint8_t*)&main_module_data;

	return app_data[MM_SS_TIME_STATUS_REG] & MM_SS_TIME_STATUS_ACT_MASK;
}

uint8_t mm_reg_get_ss_time_status_display(void)
{
	uint8_t *app_data = (uint8_t*)&main_module_data;

	return (app_data[MM_SS_TIME_STATUS_REG] & MM_SS_TIME_STATUS_DISPLAY_MASK) >> 1;
}

void mm_reg_set_ss_time_status_active(uint8_t active_status)
{
	uint8_t *app_data = (uint8_t*)&main_module_data;

	if (active_status != 0)
		app_data[MM_SS_TIME_STATUS_REG] |= MM_SS_TIME_STATUS_ACT_MASK;
	else
		app_data[MM_SS_TIME_STATUS_REG] &= ~MM_SS_TIME_STATUS_ACT_MASK;
}

void mm_reg_set_ss_time_status_display(uint8_t display_status)
{
	uint8_t *app_data = (uint8_t*)&main_module_data;

	if (display_status != 0)
		app_data[MM_SS_TIME_STATUS_REG] |= MM_SS_TIME_STATUS_DISPLAY_MASK;
	else
		app_data[MM_SS_TIME_STATUS_REG] &= ~MM_SS_TIME_STATUS_DISPLAY_MASK;
}

void mm_reg_reset_ss_time_status(void)
{
	uint8_t *app_data = (uint8_t*)&main_module_data;

	app_data[MM_SS_TIME_STATUS_REG] = MM_SS_TIME_STATUS_DEFAULT;
}


timer_t mm_reg_get_ss_time(void)
{
	uint8_t *app_data = (uint8_t *)&main_module_data;
	timer_t ss_time;

	ss_time.minutes      = app_data[MM_SS_TIME_M_REG];
	ss_time.seconds      = (app_data[MM_SS_TIME_S_REG] & MM_SS_TIME_S_MASK) >> MM_SS_TIME_S_POS;
	ss_time.milliseconds = ((uint16_t)(app_data[MM_SS_TIME_S_REG] & MM_SS_TIME_MS_MSB_MASK) << 8) |
	                       app_data[MM_SS_TIME_MS_LSB_REG];

	return ss_time;
}

void mm_reg_set_ss_time(timer_t ss_time)
{
	uint8_t *app_data = (uint8_t *)&main_module_data;

	app_data[MM_SS_TIME_M_REG]      = ss_time.minutes;
	app_data[MM_SS_TIME_S_REG]      = ((ss_time.seconds << MM_SS_TIME_S_POS) & MM_SS_TIME_S_MASK) |
	                                  ((uint8_t)(ss_time.milliseconds >> 8) & MM_SS_TIME_MS_MSB_MASK);
	app_data[MM_SS_TIME_MS_LSB_REG] = (uint8_t)(ss_time.milliseconds & 0xFF);
}

void mm_reg_reset_ss_time(void)
{
	uint8_t *app_data = (uint8_t *)&main_module_data;

	app_data[MM_SS_TIME_M_REG]      = MM_SS_TIME_DEFAULT;
	app_data[MM_SS_TIME_S_REG]      = MM_SS_TIME_DEFAULT;
	app_data[MM_SS_TIME_MS_LSB_REG] = MM_SS_TIME_DEFAULT;
}


led_color_t mm_reg_get_external_led_color(void)
{
	uint8_t *app_data = (uint8_t *)&main_module_data;
	led_color_t color;

	color.red   = app_data[MM_EXTERNAL_RGB_LED_RED_REG];
	color.green = app_data[MM_EXTERNAL_RGB_LED_GREEN_REG];
	color.blue  = app_data[MM_EXTERNAL_RGB_LED_BLUE_REG];

	return color;
}

void mm_reg_set_external_led_color(led_color_t color)
{
	uint8_t *app_data = (uint8_t *)&main_module_data;

	app_data[MM_EXTERNAL_RGB_LED_RED_REG]   = color.red;
	app_data[MM_EXTERNAL_RGB_LED_GREEN_REG] = color.green;
	app_data[MM_EXTERNAL_RGB_LED_BLUE_REG]  = color.blue;
}

void mm_reg_reset_external_led_color(void)
{
	uint8_t *app_data = (uint8_t *)&main_module_data;

	app_data[MM_EXTERNAL_RGB_LED_RED_REG]   = MM_EXTERNAL_RGB_LED_DEFAULT;
	app_data[MM_EXTERNAL_RGB_LED_GREEN_REG] = MM_EXTERNAL_RGB_LED_DEFAULT;
	app_data[MM_EXTERNAL_RGB_LED_BLUE_REG]  = MM_EXTERNAL_RGB_LED_DEFAULT;
}

uint8_t mm_reg_get_external_led_difficulty(void)
{
	uint8_t *app_data = (uint8_t *)&main_module_data;

	return app_data[MM_EXTERNAL_RGB_LED_DIFF_REG];
}

void mm_reg_set_external_led_difficulty(uint8_t difficulty)
{
	uint8_t *app_data = (uint8_t *)&main_module_data;

	app_data[MM_EXTERNAL_RGB_LED_DIFF_REG] = difficulty;
}

void mm_reg_reset_external_led_difficulty(void)
{
	uint8_t *app_data = (uint8_t *)&main_module_data;

	app_data[MM_EXTERNAL_RGB_LED_DIFF_REG] = MM_EXTERNAL_RGB_LED_DIFF_DEFAULT;
}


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
	app_data[MM_MAX_STRIKES_REG] = MM_MAX_STRIKES_DEFAULT;
}


uint16_t mm_reg_get_game_module_sub(uint8_t module_index)
{
	if (module_index >= MAX_GAME_MODULES)
		return 0xFFFF; //todo add error message

	uint8_t reg_addr = MM_GAME_MOD_1_SUB_REG + (module_index * MM_GAME_MOD_SUB_SIZE);
	return MM_GET_U16(reg_addr);
}

void mm_reg_reset_game_module_sub(uint8_t module_index)
{
	if (module_index >= MAX_GAME_MODULES)
		return;

	uint8_t *app_data = (uint8_t *)&main_module_data;
	uint8_t reg_addr = MM_GAME_MOD_1_SUB_REG + (module_index * MM_GAME_MOD_SUB_SIZE);

	app_data[reg_addr]     = MM_GAME_MOD_SUB_DEFAULT;
	app_data[reg_addr + 1] = MM_GAME_MOD_SUB_DEFAULT;
}

void mm_reg_reset_game_module_sub_all(void)
{
	uint8_t *app_data = (uint8_t *)&main_module_data;

	memset(&app_data[MM_GAME_MOD_1_SUB_REG], MM_GAME_MOD_SUB_DEFAULT, MAX_GAME_MODULES * MM_GAME_MOD_SUB_SIZE);
}

GAME_STATUS_t mm_reg_get_module_status_status(uint8_t module_index)
{
	if (module_index >= MAX_GAME_MODULES)
		return (GAME_STATUS_t)MM_MODULE_STATUS_ERROR;

	uint8_t *app_data = (uint8_t *)&main_module_data;
	uint8_t reg_addr = MM_MODULE_1_STATUS_REG + (module_index * MM_MODULE_STATUS_SIZE);

	return (GAME_STATUS_t)(app_data[reg_addr] & MM_MODULE_STATUS_STATUS_MASK);
}

void mm_reg_set_module_status_status(uint8_t module_index, GAME_STATUS_t status)
{
	if (module_index >= MAX_GAME_MODULES)
		return;

	uint8_t *app_data = (uint8_t *)&main_module_data;
	uint8_t reg_addr = MM_MODULE_1_STATUS_REG + (module_index * MM_MODULE_STATUS_SIZE);

	app_data[reg_addr] = (app_data[reg_addr] & MM_MODULE_STATUS_STRIKE_MASK) |
	                     (status & MM_MODULE_STATUS_STATUS_MASK);
}

uint8_t mm_reg_get_module_status_strikes(uint8_t module_index)
{
	if (module_index >= MAX_GAME_MODULES)
		return MM_MODULE_STATUS_ERROR;

	uint8_t *app_data = (uint8_t *)&main_module_data;
	uint8_t reg_addr = MM_MODULE_1_STATUS_REG + (module_index * MM_MODULE_STATUS_SIZE);

	return (app_data[reg_addr] & MM_MODULE_STATUS_STRIKE_MASK) >> MM_MODULE_STATUS_STRIKE_POS;
}

void mm_reg_reset_module_status(uint8_t module_index)
{
	if (module_index >= MAX_GAME_MODULES)
		return;

	uint8_t *app_data = (uint8_t *)&main_module_data;
	uint8_t reg_addr = MM_MODULE_1_STATUS_REG + (module_index * MM_MODULE_STATUS_SIZE);

	app_data[reg_addr] = MM_MODULE_STATUS_DEFAULT;
}

void mm_reg_reset_module_status_all(void)
{
	uint8_t *app_data = (uint8_t *)&main_module_data;

	memset(&app_data[MM_MODULE_1_STATUS_REG], MM_MODULE_STATUS_DEFAULT, MAX_GAME_MODULES * MM_MODULE_STATUS_SIZE);
}

uint16_t mm_reg_get_game_mod_diff(uint8_t module_index)
{
	if (module_index >= MAX_GAME_MODULES)
		return MM_GAME_MOD_DIFF_ERROR;

	uint8_t reg_addr = MM_GAME_MOD_1_DIFF_REG + (module_index * MM_GAME_MOD_DIFF_SIZE);
	return MM_GET_U16(reg_addr);
}

void mm_reg_set_game_mod_diff(uint8_t module_index, uint16_t difficulty)
{
	if (module_index >= MAX_GAME_MODULES)
		return;

	uint8_t reg_addr = MM_GAME_MOD_1_DIFF_REG + (module_index * MM_GAME_MOD_DIFF_SIZE);
	MM_SET_U16(reg_addr, difficulty);
}

void mm_reg_reset_game_mod_diff(uint8_t module_index)
{
	if (module_index >= MAX_GAME_MODULES)
		return;

	uint8_t reg_addr = MM_GAME_MOD_1_DIFF_REG + (module_index * MM_GAME_MOD_DIFF_SIZE);
	MM_SET_U16(reg_addr, MM_GAME_MOD_DIFF_DEFAULT);
}


uint8_t mm_reg_get_dummy_addr(uint8_t dummy_index)
{
	uint8_t *app_data = (uint8_t *)&main_module_data;
	uint8_t reg_addr  = MM_DUMMY_ADDR_1_REG + (dummy_index * MM_DUMMY_ADDR_SIZE);

	return app_data[reg_addr];
}

void mm_reg_set_dummy_addr(uint8_t dummy_index, uint8_t value)
{
	uint8_t *app_data = (uint8_t *)&main_module_data;
	uint8_t reg_addr  = MM_DUMMY_ADDR_1_REG + (dummy_index * MM_DUMMY_ADDR_SIZE);

	app_data[reg_addr] = value;
}

void mm_reg_reset_dummy_addr(uint8_t dummy_index)
{
	uint8_t *app_data = (uint8_t *)&main_module_data;
	uint8_t reg_addr  = MM_DUMMY_ADDR_1_REG + (dummy_index * MM_DUMMY_ADDR_SIZE);

	app_data[reg_addr] = mm_dummy_addr_defaults[dummy_index];
}

void mm_reg_reset_dummy_addr_all(void)
{
	for (uint8_t i = 0; i < 5; i++)
	{
		mm_reg_reset_dummy_addr(i);
	}
}


/*************************************************************
 * READ AND WRITE FUNCTIONS
 ************************************************************/

void mm_reg_write_game_status(uint8_t module_index)
{
	if (module_index >= MAX_GAME_MODULES)
		return;

	uint8_t dev_addr = get_dev_addr_from_mod_index(module_index);

	i2c_write(dev_addr, GM_GAME_STATUS_REG, MM_GAME_STATUS_REG, GM_GAME_STATUS_SIZE);
}



void mm_reg_write_level(uint8_t module_index)
{
	if (module_index >= MAX_GAME_MODULES)
		return;

	uint8_t dev_addr = get_dev_addr_from_mod_index(module_index);

	i2c_write(dev_addr, GM_LEVEL_REG, MM_LEVEL_REG, GM_LEVEL_SIZE);
}

void mm_reg_write_start_time(uint8_t module_index)
{
	if (module_index >= MAX_GAME_MODULES)
		return;

	uint8_t dev_addr = get_dev_addr_from_mod_index(module_index);

	i2c_write(dev_addr, GM_START_TIME_S_REG, MM_START_TIME_S_REG, GM_START_TIME_SIZE);
}

void mm_reg_read_game_mod_id(uint8_t module_index)
{
	if (module_index >= MAX_GAME_MODULES)
		return;

	if (!( mm_reg_get_conn_modules() & (1 << module_index)))
	{
		mm_reg_reset_game_module_id(module_index);
		return;
	}

	uint8_t dev_addr = get_dev_addr_from_mod_index(module_index);
	uint8_t mm_reg_addr = MM_GAME_MOD_1_ID_REG + (module_index * MM_GAME_MOD_ID_SIZE);

	if (i2c_read(dev_addr, GM_GAME_ID_REG, mm_reg_addr, GM_GAME_ID_SIZE) != SUCCESS)
	{
		mm_reg_reset_game_module_id(module_index);
	}
}

void mm_reg_read_game_mod_id_all(void)
{
	for (uint8_t i = 0; i < MAX_GAME_MODULES; i++)
	{
		mm_reg_read_game_mod_id(i);
	}
}

void mm_reg_write_ss_time_status(uint8_t module_index)
{
	if (module_index >= MAX_GAME_MODULES)
		return;

	uint8_t dev_addr = get_dev_addr_from_mod_index(module_index);

	i2c_write(dev_addr, GM_SS_TIME_STATUS_REG, MM_SS_TIME_STATUS_REG, GM_SS_TIME_STATUS_SIZE);
}

void mm_reg_write_ss_time(uint8_t module_index)
{
	if (module_index >= MAX_GAME_MODULES)
		return;

	uint8_t dev_addr = get_dev_addr_from_mod_index(module_index);

	i2c_write(dev_addr, GM_SS_TIME_REG, MM_SS_TIME_REG, GM_SS_TIME_SIZE);
}

void mm_reg_write_external_rgb_led(uint8_t module_index)
{
	if (module_index >= MAX_GAME_MODULES)
		return;

	uint8_t dev_addr = get_dev_addr_from_mod_index(module_index);

	i2c_write(dev_addr, GM_EXTERNAL_RGB_LED_REG, MM_EXTERNAL_RGB_LED_REG, GM_EXTERNAL_RGB_LED_SIZE);
}

void mm_reg_write_external_rgb_led_diff(uint8_t module_index)
{
	if (module_index >= MAX_GAME_MODULES)
		return;

	uint8_t dev_addr = get_dev_addr_from_mod_index(module_index);

	i2c_write(dev_addr, GM_EXTERNAL_RGB_LED_DIFF_REG, MM_EXTERNAL_RGB_LED_DIFF_REG, GM_EXTERNAL_RGB_LED_DIFF_SIZE);
}

void mm_reg_write_max_strikes(uint8_t module_index)
{
	if (module_index >= MAX_GAME_MODULES)
		return;

	uint8_t dev_addr = get_dev_addr_from_mod_index(module_index);

	i2c_write(dev_addr, GM_MAX_STRIKES_REG, MM_MAX_STRIKES_REG, GM_MAX_STRIKES_SIZE);
}

void mm_reg_read_game_mod_sub(uint8_t module_index)
{
	if (module_index >= MAX_GAME_MODULES)
		return;

	uint8_t dev_addr = get_dev_addr_from_mod_index(module_index);
	uint8_t mm_reg_addr = MM_GAME_MOD_1_SUB_REG + (module_index * MM_GAME_MOD_SUB_SIZE);

	i2c_read(dev_addr, GM_GAME_MOD_SUB_REG, mm_reg_addr, GM_GAME_MOD_SUB_SIZE);
}

void mm_reg_read_module_status(uint8_t module_index)
{
	if (module_index >= MAX_GAME_MODULES)
		return;

	if (!(mm_reg_get_conn_modules() & (1 << module_index)))
	{
		mm_reg_reset_module_status(module_index);
		return;
	}

	uint8_t dev_addr = get_dev_addr_from_mod_index(module_index);
	uint8_t mm_reg_addr = MM_MODULE_1_STATUS_REG + (module_index * MM_MODULE_STATUS_SIZE);

	if (i2c_read(dev_addr, GM_MODULE_STATUS_REG, mm_reg_addr, GM_MODULE_STATUS_SIZE) != SUCCESS)
	{
		mm_reg_reset_module_status(module_index);
	}
}

void mm_reg_write_module_status(uint8_t module_index)
{
	if (module_index >= MAX_GAME_MODULES)
		return;

	if (!(mm_reg_get_conn_modules() & (1 << module_index)))
		return;

	uint8_t dev_addr = get_dev_addr_from_mod_index(module_index);
	uint8_t mm_reg_addr = MM_MODULE_1_STATUS_REG + (module_index * MM_MODULE_STATUS_SIZE);

	i2c_write(dev_addr, GM_MODULE_STATUS_REG, mm_reg_addr, GM_MODULE_STATUS_SIZE);
}

void mm_reg_write_module_status_all(void)
{
	for (uint8_t i = 0; i < MAX_GAME_MODULES; i++)
	{
		mm_reg_write_module_status(i);
	}
}

void mm_reg_read_module_status_all(void)
{
	for (uint8_t i = 0; i < MAX_GAME_MODULES; i++)
	{
		mm_reg_read_module_status(i);
	}
}

void mm_reg_write_game_mod_diff(uint8_t module_index)
{
	if (module_index >= MAX_GAME_MODULES)
		return;

	uint8_t dev_addr = get_dev_addr_from_mod_index(module_index);
	uint8_t mm_reg_addr = MM_GAME_MOD_1_DIFF_REG + (module_index * MM_GAME_MOD_DIFF_SIZE);

	i2c_write(dev_addr, GM_GAME_MOD_DIFF_REG, mm_reg_addr, GM_GAME_MOD_DIFF_SIZE);
}
