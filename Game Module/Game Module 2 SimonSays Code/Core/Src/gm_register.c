/*
 * gm_register.c
 *
 *  Created on: 3 dec 2026
 *      Author: A_Wil
 */

#include "string.h"

#include <i2c_slave.h>
#include <gm_register.h>

//TODO move this to this library, to be exclusively available from this library and maybe also the i2c lib
extern Data_Structure_MainModule_TypeDef game_module_data;

static const uint8_t gm_dummy_addr_defaults[5] =
{
	GM_DUMMY_ADDR_1_DEFAULT,
	GM_DUMMY_ADDR_2_DEFAULT,
	GM_DUMMY_ADDR_3_DEFAULT,
	GM_DUMMY_ADDR_4_DEFAULT,
	GM_DUMMY_ADDR_5_DEFAULT
};


uint8_t gm_reg_get_dev_addr(void)
{
	uint8_t *app_data = (uint8_t *)&game_module_data;

	return app_data[GM_DEV_ADDR_REG];
}

void gm_reg_set_dev_addr(uint8_t dev_addr)
{
	uint8_t *app_data = (uint8_t *)&game_module_data;

	app_data[GM_DEV_ADDR_REG] = dev_addr;
}

void gm_reg_reset_dev_addr(void)
{
	uint8_t *app_data = (uint8_t *)&game_module_data;

	app_data[GM_DEV_ADDR_REG] = GM_DEV_ADDR_DEFAULT;
}


uint16_t gm_reg_get_game_id(void)
{
	return GM_GET_U16(GM_GAME_ID_REG);
}

void gm_reg_set_game_id(uint16_t game_id)
{
	GM_SET_U16(GM_GAME_ID_REG, game_id);
}

void gm_reg_reset_game_id(void)
{
	GM_SET_U16(GM_GAME_ID_REG, GM_GAME_ID_DEFAULT);
}


//todo not currently used
//uint8_t gm_reg_get_err_code(void);
//void gm_reg_set_err_code(uint8_t error_code);
//void gm_reg_reset_err_code(void);


GAME_STATUS_t gm_reg_get_game_status(void)
{
	uint8_t *app_data = (uint8_t *)&game_module_data;

	return (GAME_STATUS_t)(app_data[GM_GAME_STATUS_REG] & GM_GAME_STATUS_STATUS_MASK);
}

void gm_reg_set_game_status(GAME_STATUS_t game_status)
{
	uint8_t *app_data = (uint8_t *)&game_module_data;

	app_data[GM_GAME_STATUS_REG] =	(app_data[GM_GAME_STATUS_REG] & GM_GAME_STATUS_STRIKE_MASK) |
									(game_status & GM_GAME_STATUS_STATUS_MASK);
}

void gm_reg_reset_game_status(void)
{
	uint8_t *app_data = (uint8_t *)&game_module_data;

	app_data[GM_GAME_STATUS_REG] =	(app_data[GM_GAME_STATUS_REG] & GM_GAME_STATUS_STRIKE_MASK) |
									(GM_GAME_STATUS_STATUS_DEFAULT & GM_GAME_STATUS_STATUS_MASK);
}


uint8_t gm_reg_get_game_status_strikes(void)
{
	uint8_t *app_data = (uint8_t *)&game_module_data;

	return (app_data[GM_GAME_STATUS_REG] & GM_GAME_STATUS_STRIKE_MASK) >> GM_GAME_STATUS_STRIKE_POS;
}

void gm_reg_set_game_status_strikes(uint8_t strikes)
{
	uint8_t *app_data = (uint8_t *)&game_module_data;

	app_data[GM_GAME_STATUS_REG] =	((strikes << GM_GAME_STATUS_STRIKE_POS) & GM_GAME_STATUS_STRIKE_MASK) |
									(app_data[GM_GAME_STATUS_REG] & GM_GAME_STATUS_STATUS_MASK);
}

void gm_reg_reset_game_status_strikes(void)
{
	uint8_t *app_data = (uint8_t *)&game_module_data;

	app_data[GM_GAME_STATUS_REG] =	(GM_GAME_STATUS_STRIKE_DEFAULT & GM_GAME_STATUS_STRIKE_MASK) |
									(app_data[GM_GAME_STATUS_REG] & GM_GAME_STATUS_STATUS_MASK);
}


uint16_t gm_reg_get_level(void)
{
	return GM_GET_U16(GM_LEVEL_REG);
}

void gm_reg_set_level(uint16_t level)
{
	GM_SET_U16(GM_LEVEL_REG, level);
}

void gm_reg_reset_level(void)
{
	GM_SET_U16(GM_LEVEL_REG, GM_LEVEL_DEFAULT);
}


timer_t gm_reg_get_start_time(void)
{
	uint8_t *app_data = (uint8_t *)&game_module_data;
	timer_t start_time = {0};

	start_time.minutes = app_data[GM_START_TIME_M_REG];
	start_time.seconds = app_data[GM_START_TIME_S_REG] & GM_START_TIME_S_MASK;

	return start_time;
}

void gm_reg_set_start_time(timer_t start_time)
{
	uint8_t *app_data = (uint8_t *)&game_module_data;

	if (start_time.seconds > 59)
		start_time.seconds = 59;

	app_data[GM_START_TIME_M_REG] = start_time.minutes;
	app_data[GM_START_TIME_S_REG] = start_time.seconds;
}

void gm_reg_reset_start_time(void)
{
	uint8_t *app_data = (uint8_t *)&game_module_data;

	app_data[GM_START_TIME_M_REG] = GM_START_TIME_DEFAULT;
	app_data[GM_START_TIME_S_REG] = GM_START_TIME_DEFAULT;
}

uint8_t gm_reg_get_ss_time_status(void)
{
	uint8_t *app_data = (uint8_t *)&game_module_data;

	return app_data[GM_SS_TIME_STATUS_REG];
}

uint8_t gm_reg_get_ss_time_status_active(void)
{
	uint8_t *app_data = (uint8_t *)&game_module_data;

	return app_data[GM_SS_TIME_STATUS_REG] & GM_SS_TIME_STATUS_ACTIVE_MASK;
}

uint8_t gm_reg_get_ss_time_status_display(void)
{
	uint8_t *app_data = (uint8_t *)&game_module_data;

	return (app_data[GM_SS_TIME_STATUS_REG] & GM_SS_TIME_STATUS_DISPLAY_MASK) >> 1;
}

void gm_reg_set_ss_time_status_active(uint8_t active_status)
{
	uint8_t *app_data = (uint8_t *)&game_module_data;

	if (active_status != 0)
		app_data[GM_SS_TIME_STATUS_REG] |= GM_SS_TIME_STATUS_ACTIVE_MASK;
	else
		app_data[GM_SS_TIME_STATUS_REG] &= ~GM_SS_TIME_STATUS_ACTIVE_MASK;
}

void gm_reg_set_ss_time_status_display(uint8_t display_status)
{
	uint8_t *app_data = (uint8_t *)&game_module_data;

	if (display_status != 0)
		app_data[GM_SS_TIME_STATUS_REG] |= GM_SS_TIME_STATUS_DISPLAY_MASK;
	else
		app_data[GM_SS_TIME_STATUS_REG] &= ~GM_SS_TIME_STATUS_DISPLAY_MASK;
}

void gm_reg_reset_ss_time_status(void)
{
	uint8_t *app_data = (uint8_t *)&game_module_data;

	app_data[GM_SS_TIME_STATUS_REG] = GM_SS_TIME_STATUS_DEFAULT;
}


timer_t gm_reg_get_ss_time(void)
{
	uint8_t *app_data = (uint8_t *)&game_module_data;
	timer_t ss_time;

	ss_time.minutes      = app_data[GM_SS_TIME_M_REG];
	ss_time.seconds      = (app_data[GM_SS_TIME_S_REG] & GM_SS_TIME_S_MASK) >> GM_SS_TIME_S_POS;
	ss_time.milliseconds = ((uint16_t)(app_data[GM_SS_TIME_S_REG] & GM_SS_TIME_MS_MSB_MASK) << 8) |
	                       app_data[GM_SS_TIME_MS_LSB_REG];

	return ss_time;
}

void gm_reg_set_ss_time(timer_t ss_time)
{
	uint8_t *app_data = (uint8_t *)&game_module_data;

	app_data[GM_SS_TIME_M_REG]      = ss_time.minutes;
	app_data[GM_SS_TIME_S_REG]      = ((ss_time.seconds << GM_SS_TIME_S_POS) & GM_SS_TIME_S_MASK) |
	                                  ((uint8_t)(ss_time.milliseconds >> 8) & GM_SS_TIME_MS_MSB_MASK);
	app_data[GM_SS_TIME_MS_LSB_REG] = (uint8_t)(ss_time.milliseconds & 0xFF);
}

void gm_reg_reset_ss_time(void)
{
	uint8_t *app_data = (uint8_t *)&game_module_data;

	app_data[GM_SS_TIME_M_REG]      = GM_SS_TIME_DEFAULT;
	app_data[GM_SS_TIME_S_REG]      = GM_SS_TIME_DEFAULT;
	app_data[GM_SS_TIME_MS_LSB_REG] = GM_SS_TIME_DEFAULT;
}


led_color_t gm_reg_get_external_led_color(void)
{
	uint8_t *app_data = (uint8_t *)&game_module_data;
	led_color_t color;

	color.red   = app_data[GM_EXTERNAL_RGB_LED_RED_REG];
	color.green = app_data[GM_EXTERNAL_RGB_LED_GREEN_REG];
	color.blue  = app_data[GM_EXTERNAL_RGB_LED_BLUE_REG];

	return color;
}

void gm_reg_set_external_led_color(led_color_t color)
{
	uint8_t *app_data = (uint8_t *)&game_module_data;

	app_data[GM_EXTERNAL_RGB_LED_RED_REG]   = color.red;
	app_data[GM_EXTERNAL_RGB_LED_GREEN_REG] = color.green;
	app_data[GM_EXTERNAL_RGB_LED_BLUE_REG]  = color.blue;
}

void gm_reg_reset_external_led_color(void)
{
	uint8_t *app_data = (uint8_t *)&game_module_data;

	app_data[GM_EXTERNAL_RGB_LED_RED_REG]   = GM_EXTERNAL_RGB_LED_DEFAULT;
	app_data[GM_EXTERNAL_RGB_LED_GREEN_REG] = GM_EXTERNAL_RGB_LED_DEFAULT;
	app_data[GM_EXTERNAL_RGB_LED_BLUE_REG]  = GM_EXTERNAL_RGB_LED_DEFAULT;
}


uint8_t gm_reg_get_external_led_difficulty(void)
{
	uint8_t *app_data = (uint8_t *)&game_module_data;

	return app_data[GM_EXTERNAL_RGB_LED_DIFF_REG];
}

void gm_reg_set_external_led_difficulty(uint8_t difficulty)
{
	uint8_t *app_data = (uint8_t *)&game_module_data;

	app_data[GM_EXTERNAL_RGB_LED_DIFF_REG] = difficulty;
}

void gm_reg_reset_external_led_difficulty(void)
{
	uint8_t *app_data = (uint8_t *)&game_module_data;

	app_data[GM_EXTERNAL_RGB_LED_DIFF_REG] = GM_EXTERNAL_RGB_LED_DIFF_DEFAULT;
}


uint8_t gm_reg_get_max_strikes(void)
{
	uint8_t *app_data = (uint8_t *)&game_module_data;

	return app_data[GM_MAX_STRIKES_REG];
}

void gm_reg_set_max_strikes(uint8_t max_strikes)
{
	uint8_t *app_data = (uint8_t *)&game_module_data;

	app_data[GM_MAX_STRIKES_REG] = max_strikes;
}

void gm_reg_reset_max_strikes(void)
{
	uint8_t *app_data = (uint8_t *)&game_module_data;

	app_data[GM_MAX_STRIKES_REG] = GM_MAX_STRIKES_DEFAULT;
}


uint16_t gm_reg_get_game_mod_sub(void)
{
	return GM_GET_U16(GM_GAME_MOD_SUB_REG);
}

void gm_reg_set_game_mod_sub(uint16_t sub)
{
	GM_SET_U16(GM_GAME_MOD_SUB_REG, sub);
}

void gm_reg_reset_game_mod_sub(void)
{
	GM_SET_U16(GM_GAME_MOD_SUB_REG, GM_GAME_MOD_SUB_DEFAULT);
}


GAME_STATUS_t gm_reg_get_module_status_status(void)
{
	uint8_t *app_data = (uint8_t *)&game_module_data;

	return (GAME_STATUS_t)(app_data[GM_MODULE_STATUS_REG] & GM_MODULE_STATUS_STATUS_MASK);
}

void gm_reg_set_module_status_status(GAME_STATUS_t status)
{
	uint8_t *app_data = (uint8_t *)&game_module_data;

	app_data[GM_MODULE_STATUS_REG] = (app_data[GM_MODULE_STATUS_REG] & GM_MODULE_STATUS_STRIKE_MASK) |
	                                 (status & GM_MODULE_STATUS_STATUS_MASK);
}

uint8_t gm_reg_get_module_status_strikes(void)
{
	uint8_t *app_data = (uint8_t *)&game_module_data;

	return (app_data[GM_MODULE_STATUS_REG] & GM_MODULE_STATUS_STRIKE_MASK) >> GM_MODULE_STATUS_STRIKE_POS;
}

void gm_reg_set_module_status_strikes(uint8_t strikes)
{
	uint8_t *app_data = (uint8_t *)&game_module_data;

	app_data[GM_MODULE_STATUS_REG] = ((strikes << GM_MODULE_STATUS_STRIKE_POS) & GM_MODULE_STATUS_STRIKE_MASK) |
	                                 (app_data[GM_MODULE_STATUS_REG] & GM_MODULE_STATUS_STATUS_MASK);
}

void gm_reg_reset_module_status(void)
{
	uint8_t *app_data = (uint8_t *)&game_module_data;

	app_data[GM_MODULE_STATUS_REG] = GM_MODULE_STATUS_DEFAULT;
}


uint16_t gm_reg_get_game_mod_diff(void)
{
	return GM_GET_U16(GM_GAME_MOD_DIFF_REG);
}

void gm_reg_set_game_mod_diff(uint16_t difficulty)
{
	GM_SET_U16(GM_GAME_MOD_DIFF_REG, difficulty);
}

void gm_reg_reset_game_mod_diff(void)
{
	GM_SET_U16(GM_GAME_MOD_DIFF_REG, GM_GAME_MOD_DIFF_DEFAULT);
}


uint8_t gm_reg_get_dummy_addr(uint8_t dummy_index)
{
	uint8_t *app_data = (uint8_t *)&game_module_data;
	uint8_t reg_addr  = GM_DUMMY_ADDR_1_REG + (dummy_index * GM_DUMMY_ADDR_SIZE);

	return app_data[reg_addr];
}

void gm_reg_set_dummy_addr(uint8_t dummy_index, uint8_t value)
{
	uint8_t *app_data = (uint8_t *)&game_module_data;
	uint8_t reg_addr  = GM_DUMMY_ADDR_1_REG + (dummy_index * GM_DUMMY_ADDR_SIZE);

	app_data[reg_addr] = value;
}

void gm_reg_reset_dummy_addr(uint8_t dummy_index)
{
	uint8_t *app_data = (uint8_t *)&game_module_data;
	uint8_t reg_addr  = GM_DUMMY_ADDR_1_REG + (dummy_index * GM_DUMMY_ADDR_SIZE);

	app_data[reg_addr] = gm_dummy_addr_defaults[dummy_index];
}

void gm_reg_reset_dummy_addr_all(void)
{
	for (uint8_t i = 0; i < 5; i++)
	{
		gm_reg_reset_dummy_addr(i);
	}
}

/*************************************************************
 * READ AND WRITE FUNCTIONS
 ************************************************************/

void gm_reg_write_module_status(void)
{
	uint8_t dev_addr = gm_reg_get_dev_addr();

	if (dev_addr < GAME_MODULE_1_DEV_ADDR || dev_addr >= (GAME_MODULE_1_DEV_ADDR + MAX_GAME_MODULES))
		return;

	uint8_t module_index = dev_addr - GAME_MODULE_1_DEV_ADDR;
	uint8_t mm_reg_addr  = MM_MODULE_1_STATUS_REG + (module_index * MM_MODULE_STATUS_SIZE);

	i2c_write_IT(mm_reg_addr, GM_MODULE_STATUS_REG, MM_MODULE_STATUS_SIZE);
}
