/*
 * spel_module.h
 *
 *  Created on: 15 sep 2026
 *      Author: A_Wil
 */

#ifndef INC_SPEL_MODULE_H_
#define INC_SPEL_MODULE_H_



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
#define MODULE_DEV_ADDR						GAME_MODULE_3_DEV_ADDR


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

#endif /* INC_SPEL_MODULE_H_ */
