/*
 * app_maze_module.h
 *
 *  Created on: 24 nov 2026
 *      Author: A_Wil
 */

#ifndef INC_APP_MAZE_MODULE_H_
#define INC_APP_MAZE_MODULE_H_


#include "stdint.h"

#include <game_module.h>
#include <addr_led.h>


typedef struct
{

	// what maze is chosen from the predetermaned mazes.
	uint8_t maze_level;

	// previous player position
	uint8_t player_x_prev;
	uint8_t player_y_prev;

	// current player position
	uint8_t player_x;
	uint8_t player_y;

	// starting player position
	uint8_t start_x;
	uint8_t start_y;

	// finish position
	uint8_t finish_x;
	uint8_t finish_y;

	// 1 when the game is finished
	uint8_t is_finished;

}Maze_state_TypeDef;

typedef enum
{
	MAZE_GAME_COMPLETED							= 0,
	MAZE_GAME_POWERUP,
	MAZE_GAME_INIT,
	MAZE_GAME_PLAYING,
	MAZE_GAME_STRIKE,
}e_maze_game_state_t;


/*****************************************
 * MAZE GAME SETTINGS
 *****************************************/
#define MAX_MAZE_COUNT							6
#define MAZE_SIZE_X								11
#define MAZE_SIZE_Y								11
#define MAZE_ROW_SIZE							6
#define MAZE_COLLOM_SIZE						6
#define X										0
#define Y										1

#define PLAYER_COLOR							GREEN
#define PLAYER_BRIGHTNESS						50

#define FINISH_COLOR							BLUE
#define FINISH_BRIGHTNESS						50


GAME_State_t app_gameloop(void);


#endif /* INC_APP_MAZE_MODULE_H_ */
