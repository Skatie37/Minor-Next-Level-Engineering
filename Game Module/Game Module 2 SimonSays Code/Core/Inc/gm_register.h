/*
 * gm_register.h
 *
 *  Created on: 3 dec 2026
 *      Author: A_Wil
 */

#ifndef INC_GM_REGISTER_H_
#define INC_GM_REGISTER_H_

#include "stdint.h"

#include <general_settings.h>

typedef struct
{
	uint8_t minutes;
	uint8_t seconds;
	uint16_t milliseconds;
} timer_t;

typedef struct
{
	uint8_t red;
	uint8_t green;
	uint8_t blue;
} led_color_t;


//macro that stitches lsb and msb together
#define GM_GET_U16(lsb_reg)  ((uint16_t)(((uint16_t)((uint8_t *)&game_module_data)[(lsb_reg) + 1] << 8) | \
                                          (uint16_t)((uint8_t *)&game_module_data)[(lsb_reg)]))

// Macro that stores a 16-bit value in its register
#define GM_SET_U16(lsb_reg, val) do { \
    ((uint8_t *)&game_module_data)[(lsb_reg)]     = (uint8_t)((val) & 0xFF); \
    ((uint8_t *)&game_module_data)[(lsb_reg) + 1] = (uint8_t)(((val) >> 8) & 0xFF); \
} while (0)



/*************************************************************
 * GLOBAL GET, SET AND RESET FUNCTION DEFINES
 ************************************************************/

uint8_t gm_reg_get_dev_addr(void);
void gm_reg_set_dev_addr(uint8_t dev_addr);
void gm_reg_reset_dev_addr(void);


uint16_t gm_reg_get_game_id(void);
void gm_reg_set_game_id(uint16_t game_id);
void gm_reg_reset_game_id(void);


uint8_t gm_reg_get_err_code(void);
void gm_reg_set_err_code(uint8_t error_code);
void gm_reg_reset_err_code(void);


GAME_STATUS_t gm_reg_get_game_status(void);
void gm_reg_set_game_status(GAME_STATUS_t game_status);
void gm_reg_reset_game_status(void);

uint8_t gm_reg_get_game_status_strikes(void);
void gm_reg_set_game_status_strikes(uint8_t strikes);
void gm_reg_reset_game_status_strikes(void);


uint16_t gm_reg_get_level(void);
void gm_reg_set_level(uint16_t level);
void gm_reg_reset_level(void);


timer_t gm_reg_get_start_time(void);
void gm_reg_set_start_time(timer_t start_time);
void gm_reg_reset_start_time(void);


uint8_t gm_reg_get_ss_time_status(void);
uint8_t gm_reg_get_ss_time_status_active(void);
uint8_t gm_reg_get_ss_time_status_display(void);
void gm_reg_set_ss_time_status(uint8_t status);
void gm_reg_set_ss_time_status_active(uint8_t active_status);
void gm_reg_set_ss_time_status_display(uint8_t display_status);
void gm_reg_reset_ss_time_status(void);


timer_t gm_reg_get_ss_time(void);
void gm_reg_set_ss_time(timer_t ss_time);
void gm_reg_reset_ss_time(void);


led_color_t gm_reg_get_external_led_color(void);
void gm_reg_set_external_led_color(led_color_t color);
void gm_reg_reset_external_led_color(void);


uint8_t gm_reg_get_external_led_difficulty(void);
void gm_reg_set_external_led_difficulty(uint8_t difficulty);
void gm_reg_reset_external_led_difficulty(void);


uint8_t gm_reg_get_max_strikes(void);
void gm_reg_set_max_strikes(uint8_t max_strikes);
void gm_reg_reset_max_strikes(void);


uint16_t gm_reg_get_game_mod_sub(void);
void gm_reg_set_game_mod_sub(uint16_t sub);
void gm_reg_reset_game_mod_sub(void);


GAME_STATUS_t gm_reg_get_module_status_status(void);
void gm_reg_set_module_status_status(GAME_STATUS_t status);
uint8_t gm_reg_get_module_status_strikes(void);
void gm_reg_set_module_status_strikes(uint8_t strikes);
void gm_reg_reset_module_status(void);


uint16_t gm_reg_get_game_mod_diff(void);
void gm_reg_set_game_mod_diff(uint16_t difficulty);
void gm_reg_reset_game_mod_diff(void);


uint8_t gm_reg_get_dummy_addr(uint8_t dummy_index);
void gm_reg_set_dummy_addr(uint8_t dummy_index, uint8_t value);
void gm_reg_reset_dummy_addr(uint8_t dummy_index);
void gm_reg_reset_dummy_addr_all(void);

/*************************************************************
 * GLOBAL READ AND WRITE FUNCTIONS
 ************************************************************/

void gm_reg_write_module_status(void);

#endif /* INC_GM_REGISTER_H_ */
