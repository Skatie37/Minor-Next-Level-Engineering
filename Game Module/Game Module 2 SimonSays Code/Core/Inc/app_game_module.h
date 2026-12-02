/*
 * app_game_module.h
 *
 *  Created on: 28 nov 2026
 *      Author: A_Wil
 */

#ifndef INC_APP_GAME_MODULE_H_
#define INC_APP_GAME_MODULE_H_

#include <stdint.h>
#include <game_module.h>


/************************************************
 * GLOBAL FUNCTION DEFINES
 ************************************************/
GAME_State_t app_gameloop(void);
void app_gameloop_reset(void);

#define EXT_LED_COLORS_COUNT							4	//counter of the howmany different colors the external RGB LED can be
															// currently: RED, GREEN, BLUE, YELLOW

#define EXT_LED_YELLOW_NUM								0
#define EXT_LED_RED_NUM									1
#define EXT_LED_GREEN_NUM								2
#define EXT_LED_BLUE_NUM								3


#define MAX_STRIKES										5+1	// current max strikes 5, +1 because 0 strikes is also an option
#define COLOR_BUTTON_COUNT								4
#define SIMSAYS_TOTAL_LEVELS							9 //todo temp 9
#define MIN_SEQUENCE_LENGHT								3 //todo tweak depending if its too easy or too hard
#define MAX_SEQUENCE_LENGHT								5 //todo tweak depending if its too easy or too hard

#define Y_BUTTON										0	//yellow button
#define R_BUTTON										1	//red button
#define G_BUTTON										2	//green button
#define B_BUTTON										3	//blue button

// Sequence timing configuration (ms)
#define SEQ_LED_DURATION_MS     500  						// Total ON+OFF duration of one LED flash
#define SEQ_GAP_DURATION_MS     200  						// Pause between consecutive LED flashes
#define SEQ_LED_BRIGHTNESS      100
#define SEQ_LED_BRIGHTNESS_WHITE 60
#define SEQ_IDLE_REPEAT_MS      5000 						// Replay sequence after 10 seconds of no input

typedef enum
{
	APP_GAMESTATE_POWERUP					= 0,
	APP_GAMESTATE_INIT,
	APP_GAMESTATE_GAMELOOP,
	APP_GAMESTATE_STRIKE,
	APP_GAMESTATE_COMPLETED

}app_state_Enum;

typedef struct
{
	uint8_t colors[COLOR_BUTTON_COUNT];

}level_TypeDef;

typedef struct
{
	app_state_Enum gamestate;

	uint8_t sequence_lenght; //todo make it depend on difficulty

	uint8_t sequence_current;
	uint8_t sequence_stage;

	//sequence filled with what button should be pressed. //todo make a struct with that light blinks? for data collection
	uint8_t sequence[MAX_SEQUENCE_LENGHT];

	uint32_t ext_led_color;

	uint8_t ext_led_color_num;	//ext led color translated to a number, correlating to the level array
								// yellow	= 0
								// red		= 1
								// green	= 2
								// blue		= 3

	uint8_t current_strikes;

	uint8_t button_pressed;


}simsays_gamedata_TypeDef;




#endif /* INC_APP_GAME_MODULE_H_ */
