/*
 * spel_module.h
 *
 *  Created on: 15 sep 2026
 *      Author: A_Wil
 */

#ifndef INC_SPEL_MODULE_H_
#define INC_SPEL_MODULE_H_


#include "stdint.h"
#include "stdlib.h"
#include <general_settings.h>


typedef enum
{
	GAME_IDLE	= 0,
	GAME_STANDBY,
	GAME_INIT,
	GAME_LOOP_INIT,
	GAME_LOOP,
	GAME_LOOP_STRIKE,
	GAME_LOOP_COMPLETED,
	GAME_LOOP_TIMEOUT,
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
//#define MODULE_DEV_ADDR						GAME_MODULE_5_DEV_ADDR	//TODO temp dev addr,this should be read from the resistor on the connector plate

#define SS_TIME_UNSUBSCIBED					0x00
#define SS_TIME_SUBSCIBED					0x01


/*****************************************
 * TIMER DEFINES
 ****************************************/
#define GM_TIMER_FINISHED					0
#define GM_TIMER_MILLISECONDS				1
#define GM_TIMER_SECONDS					2
#define GM_TIMER_MINUTES					3
#define GM_TIMER_ERROR						4


/*****************************************
 * ADC DEFINES
 ****************************************/
#define ADC_DEV_ADDR_1_UPPER_LIMIT			UINT16_C(4096)
#define ADC_DEV_ADDR_1_LOWER_LIMIT			UINT16_C(3910)
#define ADC_DEV_ADDR_2_UPPER_LIMIT			UINT16_C(3910)
#define ADC_DEV_ADDR_2_LOWER_LIMIT			UINT16_C(3476)
#define ADC_DEV_ADDR_3_UPPER_LIMIT			UINT16_C(3476)
#define ADC_DEV_ADDR_3_LOWER_LIMIT			UINT16_C(2638)
#define ADC_DEV_ADDR_4_UPPER_LIMIT			UINT16_C(2638)
#define ADC_DEV_ADDR_4_LOWER_LIMIT			UINT16_C(1210)
#define ADC_DEV_ADDR_5_UPPER_LIMIT			UINT16_C(1210)
#define ADC_DEV_ADDR_5_LOWER_LIMIT			UINT16_C(0)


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

uint8_t app_adc_get_dev_addr(void);

void gm_process_comm_do(void);
void app_gameloop_do(void);
void app_update_timer_do(void);

void app_start_gm_timer(void);
void app_stop_gm_timer(void);

/*!**********************************************************************************
 * @fn      uint8_t app_get_gm_timer_status(void)
 *
 * @brief   Checks the remaining Game Module timer values and returns the highest
 *          active time unit or finished status.
 *
 * @return  uint8_t  Timer status code:
 *                   - GM_TIMER_MINUTES:      Minutes remaining.
 *                   - GM_TIMER_SECONDS:      Only seconds/ms remaining.
 *                   - GM_TIMER_MILLISECONDS: Only milliseconds remaining.
 *                   - GM_TIMER_FINISHED:     Timer reached 00:00:000.
 *                   - GM_TIMER_ERROR:        Error state.
 ************************************************************************************/
uint8_t app_get_gm_timer_status(void);

void app_get_gm_timer_digits(uint8_t digits[4]);

void app_gm_read_ext_rgb_led_color(void);

void app_gm_strike_add(void);

void rng_seed(void);
uint32_t get_random_number(uint32_t min, uint32_t max);


#endif /* INC_SPEL_MODULE_H_ */
