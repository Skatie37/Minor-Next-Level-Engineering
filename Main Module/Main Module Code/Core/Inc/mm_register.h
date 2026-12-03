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
} timer_t;

typedef struct
{
	uint8_t red;
	uint8_t green;
	uint8_t blue;
} led_color_t;


/*
 * MACROS
 */
#define MM_GET_U16(lsb_reg)  ((uint16_t)(((uint16_t)((uint8_t *)&main_module_data)[(lsb_reg) + 1] << 8) | \
                                          (uint16_t)((uint8_t *)&main_module_data)[(lsb_reg)]))

//macro that stores a 16bit value in its register
#define MM_SET_U16(lsb_reg, val) do { \
    ((uint8_t *)&main_module_data)[(lsb_reg)]     = (uint8_t)((val) & 0xFF); \
    ((uint8_t *)&main_module_data)[(lsb_reg) + 1] = (uint8_t)(((val) >> 8) & 0xFF); \
} while (0)



/*************************************************************
 * GET, SET AND RESET FUNCTIONS
 ************************************************************/

uint8_t mm_reg_get_dev_addr(void);
void mm_reg_set_dev_addr(uint8_t dev_addr);
void mm_reg_reset_dev_addr(void);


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

/*!**********************************************************************************
 * @fn      uint16_t mm_reg_get_level(void)
 *
 * @brief   Gets the 16-bit level value from the Main Module's
 *          level registers (LSB and MSB).
 *
 * @return  The current 16-bit level value stored in the Main Module registers.
 ************************************************************************************/
uint16_t mm_reg_get_level(void);
void mm_reg_set_level(uint16_t level);
void mm_reg_reset_level(void);


timer_t mm_reg_get_start_time(void);
void mm_reg_set_start_time(timer_t start_time);
void mm_reg_reset_start_time(void);


uint16_t mm_reg_get_power_3v3(void);
void mm_reg_set_power_3v3(uint16_t power_3v3);
void mm_reg_reset_power_3v3(void);


uint16_t mm_reg_get_power_5v(void);
void mm_reg_set_power_5v(uint16_t power_5v);
void mm_reg_reset_power_5v(void);


/*!**********************************************************************************
 * @fn      uint16_t mm_reg_get_conn_modules(void)
 *
 * @brief   Reads and returns the 16-bit bitmask of currently connected game modules.
 *
 * @param   None
 *
 * @note    Extracts the LSB and masked MSB registers from main_module_data and
 *          combines them into a single 16-bit bitmask, where bits 0 to 10 (from
 *          LSB to MSB) represent the connection state of game modules 1 to 11.
 *
 * @return  uint16_t  16-bit bitmask of connected modules (game modules 1–11 mapped from LSB to MSB).
 ************************************************************************************/
uint16_t mm_reg_get_conn_modules(void);
void mm_reg_set_conn_modules(uint16_t conn_modules);
void mm_reg_reset_conn_modules(void);


uint16_t mm_reg_get_game_module_id(uint8_t module_index);
void mm_reg_reset_game_module_id(uint8_t module_index);


uint8_t mm_reg_get_ss_time_status(void);
uint8_t mm_reg_get_ss_time_status_active(void);
uint8_t mm_reg_get_ss_time_status_display(void);
void mm_reg_set_ss_time_status_active(uint8_t active_status);
void mm_reg_set_ss_time_status_display(uint8_t display_status);
void mm_reg_reset_ss_time_status(void);


timer_t mm_reg_get_ss_time(void);
void mm_reg_set_ss_time(timer_t ss_time);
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
void mm_reg_reset_game_module_sub_all(void);


GAME_STATUS_t mm_reg_get_module_status_status(uint8_t module_index);
void mm_reg_set_module_status_status(uint8_t module_index, GAME_STATUS_t status);
uint8_t mm_reg_get_module_status_strikes(uint8_t module_index);
void mm_reg_reset_module_status(uint8_t module_index);
void mm_reg_reset_module_status_all(void);


uint16_t mm_reg_get_game_mod_diff(uint8_t module_index);
void mm_reg_set_game_mod_diff(uint8_t module_index, uint16_t difficulty);
void mm_reg_reset_game_mod_diff(uint8_t module_index);


uint8_t mm_reg_get_dummy_addr(uint8_t dummy_index);
void mm_reg_set_dummy_addr(uint8_t dummy_index, uint8_t value);
void mm_reg_reset_dummy_addr(uint8_t dummy_index);
void mm_reg_reset_dummy_addr_all(void);

/*
 *
 */

void mm_reg_write_game_status(uint8_t module_index);
void mm_reg_write_level(uint8_t module_index);
void mm_reg_write_start_time(uint8_t module_index);
void mm_reg_read_game_mod_id(uint8_t module_index);
void mm_reg_read_game_mod_id_all(void);
void mm_reg_write_ss_time_status(uint8_t module_index);
void mm_reg_write_ss_time(uint8_t module_index);
void mm_reg_write_external_rgb_led(uint8_t module_index);
void mm_reg_write_external_rgb_led_diff(uint8_t module_index);
void mm_reg_write_max_strikes(uint8_t module_index);
void mm_reg_read_game_mod_sub(uint8_t module_index);
void mm_reg_read_module_status(uint8_t module_index);
void mm_reg_read_module_status_all(void);
void mm_reg_write_module_status(uint8_t module_index);
void mm_reg_write_module_status_all(void);
void mm_reg_write_game_mod_diff(uint8_t module_index);



#endif /* INC_MM_REGISTER_H_ */
