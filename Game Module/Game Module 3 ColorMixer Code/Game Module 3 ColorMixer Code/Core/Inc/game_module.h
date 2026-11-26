/*
 * spel_module.h
 *
 *  Created on: 15 sep 2026
 *      Author: A_Wil
 */

#ifndef INC_SPEL_MODULE_H_
#define INC_SPEL_MODULE_H_


#include "stdint.h"
#include <general_settings.h>


typedef enum
{
	GAME_IDLE	= 0,
	GAME_STANDBY,
	GAME_INIT,
	GAME_LOOP,
	GAME_SCORESCREEN,
}GAME_State_t;

typedef struct
{
//	 * - howmany modules
//	 * - module IDs[]
//	 * - difficulty per module[]
	//

	// start time in mm:ss
	uint8_t start_time[2];
	uint8_t game_module_count;
	// selected game module IDs (position in the array determines the physical position)
	// positions are initialized at the lsb positions, they need to be repositioned based on the connected positions.
	uint16_t game_module_ID[MAX_GAME_MODULES];
	uint16_t game_module_difficulty[MAX_GAME_MODULES];
	uint32_t external_led_count;
	// above a certain difficulty, other modes can be activated, like blinking, fading or multicolor.
	uint8_t external_led_difficulty;

}Level_TypeDef;

typedef struct
{
	//Game state
	GAME_State_t game_state;
	// modules currently in play (physical position corresponds to the position in the array)
	uint8_t active_modules[MAX_GAME_MODULES];
	// module event time mm, ss and msms (the time each module was completed or caused a strike)
	uint8_t module_event_time[3][MAX_GAME_MODULES];

	// selected level
	/*
	 * 	uint8_t start_time[2];
	 * 	uint8_t module_count;
	 * 	uint16_t game_module_ID[MAX_GAME_MODULES];
	 * 	uint16_t module_difficulty[MAX_GAME_MODULES];
	 * 	uint32_t external_led_count;
	 *  above a certain difficulty, other modes can be activated, like blinking, fading or multicolor.
	 *  uint8_t external_led_difficulty;
	 */
	Level_TypeDef *level;
	// current amount of strikes (amount of mistakes made)
	uint8_t current_strikes;
	// external LED color
	uint32_t external_led_color;
	// external led mode
	uint8_t external_led_mode;
	// external led brightness
	uint8_t external_led_brightness;
	// time remaining mm, ss and msms when the game ended.
	uint16_t time_remaining[3];

}Game_Data_TypeDef;

/*****************************************
 * GAME MODULE DEFINES
 ****************************************/
#define MODULE_DEV_ADDR						GAME_MODULE_4_DEV_ADDR	//TODO temp dev addr,this should be read from the resistor on the connector plate

#define SS_TIME_UNSUBSCIBED					0x00
#define SS_TIME_SUBSCIBED					0x01


/*****************************************
 * GAMESTATUS DEFINES
 ****************************************/


/*****************************************
 * GAMESINFO DEFINES
 ****************************************/

/*****************************************
 * FUNCTION DEFINES
 ****************************************/
void app_gm_init(void);
void gm_process_comm_do(void);
void app_gameloop_do(void);
void app_get_timer(void);
void app_timer_sub(uint8_t sub);
void app_update_timer_do(void);
uint8_t app_get_active_status(void);
void app_gm_read_ext_rgb_led_color(void);
uint32_t app_gm_get_ext_rgb_led_color(void);


void app_communication_test(void);
void app_communication_test2(void);

#endif /* INC_SPEL_MODULE_H_ */
