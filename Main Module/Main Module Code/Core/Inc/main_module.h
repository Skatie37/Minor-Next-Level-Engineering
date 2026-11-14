/*
 * main_module.h
 *
 *  Created on: 15 sep 2026
 *      Author: A_Wil
 */

#ifndef INC_MAIN_MODULE_H_
#define INC_MAIN_MODULE_H_


#include "main.h"
#include "stdbool.h"
#include <general_settings.h>


typedef struct
{
	uint16_t conn_modules_mask;											//connected modules as a bitmask

	uint8_t slave_int_counter;											//store the amount of slave interrupts received
	uint8_t module_dev_address[MAX_GAME_MODULES];						//dev addresses of the modules

}Game_Data_TypeDef;


typedef enum
{
	GAME_END			= 0,
	GAME_START,
}GAME_STATUS_t;

typedef enum
{
	GAME_START_UP		= 0,
	GAME_IDLE,
	GAME_INIT,
	GAME_LOOP,
	GAME_SCORESCREEN,
}GAME_State_t;

typedef struct
{
	//STRUCT WITH ACTIVE MODULES
}Active_Modules_TypeDef;


/*****************************************
 * MAIN MODULE SETTINGS
 ****************************************/
#define MODULE_1_INT_PIN									SLAVE_1_INT_Pin
#define MODULE_2_INT_PIN									SLAVE_2_INT_Pin
#define MODULE_3_INT_PIN									SLAVE_3_INT_Pin
//#define MODULE_4_INT_PIN									SLAVE_4_INT_Pin
//#define MODULE_5_INT_PIN									SLAVE_5_INT_Pin


/*****************************************
 * COMMUNICATION DEFINES
 ****************************************/
#define NOT_READY											UINT8_C(0x00)
#define READ_READY											UINT8_C(0x01)
#define WRITE_READY											UINT8_C(0x02)

/*****************************************
 * MAIN MODULE DEFINES
 ****************************************/
#define MODULE_DEV_ADDR										MAIN_MODULE_DEV_ADDR

/*****************************************
 * GAMESTATUS DEFINES
 ****************************************/


/*****************************************
 * GAMESINFO DEFINES
 ****************************************/


/*****************************************
 * GLOBAL FUNCTION DEFINES
 ****************************************/
void app_mm_init(void);
void mm_process_comm_do(void);
void app_mm_scan_modules(void);
uint8_t mm_handle_int_data(Game_Data_TypeDef *pgame_data);
uint16_t app_mm_get_mod_conn_mask(void);
void app_set_game_status(GAME_STATUS_t status, uint8_t module_pos);
void app_set_game_status_all(GAME_STATUS_t status);
void app_set_gm_difficulty(uint16_t difficulty ,uint8_t module_pos);
void app_mm_set_ext_rgb_led_color(uint32_t color);
uint32_t app_mm_get_ext_rgb_led_color(void);

#endif /* INC_MAIN_MODULE_H_ */
