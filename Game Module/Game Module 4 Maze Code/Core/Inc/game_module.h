/*
 * spel_module.h
 *
 *  Created on: 15 sep 2026
 *      Author: A_Wil
 */

#ifndef INC_SPEL_MODULE_H_
#define INC_SPEL_MODULE_H_


#include "stdint.h"


typedef enum
{
	GAME_START_UP		= 0,
	GAME_IDLE,
	GAME_INIT,
	GAME_LOOP,
	GAME_SCORESCREEN,
}GAME_State_t;


/*****************************************
 * GAME MODULE DEFINES
 ****************************************/
#define MODULE_DEV_ADDR						GAME_MODULE_3_DEV_ADDR	//TODO temp dev addr,this should be read from the resistor on the connector plate

#define SS_TIME_UNSUBSCIBED					0x00
#define SS_TIME_SUBSCIBED					0x01

#define GAME_INACTIVE						0
#define GAME_ACTIVE							1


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
void app_ss_timer_sub(uint8_t sub);
void app_ss_timer_do(void);
uint8_t app_get_active_status(void);
void app_gm_read_ext_rgb_led_color(void);
uint32_t app_gm_get_ext_rgb_led_color(void);


void app_communication_test(void);
void app_communication_test2(void);

#endif /* INC_SPEL_MODULE_H_ */
