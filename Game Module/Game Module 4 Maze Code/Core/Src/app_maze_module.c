/*
 * app_maze_module.c
 *
 *  Created on: 24 nov 2026
 *      Author: A_Wil
 */




#include <app_maze_module.h>
#include <general_settings.h>

//for testing
#include <led.h>
extern RGB_HandleTypeDef hrgb1;

//todo update to app_button?
#include <button.h>
extern BTN_HandleTypeDef hbtn1;										//button 1 handler
extern BTN_HandleTypeDef hbtn2;										//button 2 handler
extern BTN_HandleTypeDef hbtn3;										//button 3 handler
extern BTN_HandleTypeDef hbtn4;										//button 4 handler


const uint8_t mazes[MAX_MAZE_COUNT][MAZE_SIZE_Y][MAZE_SIZE_X] =
{
	{
		{0,0,0,0,0,1,0,1,0,0,0},
		{0,1,1,1,1,1,0,1,0,1,0},
		{0,0,0,0,0,0,0,0,0,1,0},
		{1,1,1,1,0,1,1,1,1,1,0},
		{0,0,0,1,0,0,0,0,0,1,0},
		{0,1,0,1,0,1,0,1,0,1,0},
		{0,1,0,1,0,1,0,1,0,1,0},
		{1,1,0,1,0,1,0,1,0,1,0},
		{0,0,0,1,0,1,0,1,0,1,0},
		{0,1,0,1,0,1,0,1,0,1,0},
		{0,1,0,0,0,1,0,1,0,0,0},
	},

	{
		{0,0,0,0,0,0,0,0,0,0,0},
		{0,1,1,1,1,1,1,1,0,1,0},
		{0,0,0,1,0,0,0,0,0,1,0},
		{0,1,1,1,0,1,1,1,1,1,0},
		{0,0,0,1,0,0,0,1,0,0,0},
		{1,1,0,1,1,1,0,1,0,1,1},
		{0,1,0,0,0,0,0,1,0,0,0},
		{0,1,1,1,1,1,1,1,1,1,0},
		{0,0,0,0,0,0,0,0,0,0,0},
		{0,1,1,1,1,1,1,1,1,1,0},
		{0,0,0,0,0,0,0,0,0,0,0},
	},
	{
		{0,0,0,0,1,0,0,0,0,1,0},
		{0,1,1,1,1,1,0,1,1,1,0},
		{0,0,0,0,0,0,0,0,0,0,0},
		{0,1,1,1,1,1,1,1,0,1,1},
		{0,1,0,1,0,1,0,1,0,1,0},
		{0,1,0,1,0,1,0,1,1,1,0},
		{0,1,0,1,0,0,0,0,0,0,0},
		{0,1,0,1,0,1,0,1,1,1,1},
		{0,0,0,1,0,1,0,1,0,0,0},
		{1,1,0,1,0,1,1,1,0,1,1},
		{0,0,0,0,0,0,0,0,0,0,0},
	},
	{
		{0,1,0,1,0,1,0,0,0,0,0},
		{0,1,0,1,0,1,0,1,1,1,1},
		{0,1,0,0,0,0,0,1,0,0,0},
		{0,1,1,1,1,1,0,1,0,1,0},
		{0,0,0,1,0,0,0,0,0,1,0},
		{0,1,0,1,0,1,1,1,1,1,1},
		{0,1,0,1,0,1,0,1,0,1,0},
		{0,1,1,1,0,1,0,1,0,1,0},
		{0,0,0,0,0,1,0,0,0,0,0},
		{0,1,1,1,1,1,0,1,1,1,1},
		{0,0,0,0,0,0,0,0,0,0,0},
	},
	{
		{0,0,0,0,0,1,0,0,0,0,0},
		{0,1,0,1,0,1,0,1,0,1,1},
		{0,1,0,1,0,1,0,1,0,0,0},
		{0,1,0,1,1,1,0,1,0,1,1},
		{0,0,0,1,0,0,0,1,0,0,0},
		{0,1,1,1,0,1,1,1,1,1,0},
		{0,1,0,0,0,1,0,0,0,1,0},
		{0,1,1,1,1,1,0,1,0,1,0},
		{0,1,0,0,0,0,0,1,0,0,0},
		{0,1,0,1,1,1,0,1,1,1,1},
		{0,0,0,0,0,0,0,0,0,0,0},
	},
	{
		{0,0,0,1,0,0,0,0,0,0,0},
		{0,1,0,1,1,1,0,1,0,1,1},
		{0,1,0,0,0,1,0,1,0,0,0},
		{0,1,0,1,0,1,0,1,1,1,0},
		{0,1,0,1,0,1,0,0,0,0,0},
		{0,1,0,1,0,1,1,1,1,1,0},
		{0,0,0,1,0,0,0,0,0,1,0},
		{0,1,1,1,1,1,1,1,0,1,0},
		{0,0,0,1,0,0,0,0,0,1,0},
		{1,1,0,1,1,1,1,1,1,1,0},
		{0,0,0,0,0,0,0,0,0,0,0},
	}
};

// start x and y
const uint8_t start[MAX_MAZE_COUNT][2] =
{
	{0, 10},
	{4, 8},
	{10, 4},
	{10, 6},
	{6, 6},
	{4, 6}
};

// finish x and y
const uint8_t finish[MAX_MAZE_COUNT][2] =
{
	{10, 4},
	{2, 6},
	{10, 0},
	{2, 0},
	{4, 4},
	{6, 4}
};

static Maze_state_TypeDef maze_state;



/*****************************************
 * PRIVATE FUNCTIONS
 *****************************************/
void app_maze_init(uint8_t maze_level);

e_maze_state_t maze_move_up(void);
e_maze_state_t maze_move_down(void);
e_maze_state_t maze_move_right(void);
e_maze_state_t maze_move_left(void);

void maze_reset_level(void);
void maze_display_clear(void);
void maze_display_finish(void);
void maze_display_player(void);




void app_maze_init(uint8_t maze_level)
{
	Maze_state_TypeDef *pmaze = &maze_state;

	pmaze->maze_level = maze_level;

	pmaze->maze_state = APP_MAZE_GAMESTATE_POWERUP;

	pmaze->start_x = start[maze_level][X];
	pmaze->start_y = start[maze_level][Y];

	pmaze->player_x = start[maze_level][X];
	pmaze->player_y = start[maze_level][Y];

	pmaze->finish_x = finish[maze_level][X];
	pmaze->finish_y = finish[maze_level][Y];

	pmaze->is_finished = 0;

	maze_display_clear();
	maze_display_finish();
	maze_display_player();

}

GAME_State_t app_gameloop(void)
{

	BTN_State_t btn1_state = button_get_state(&hbtn1);
	BTN_State_t btn2_state = button_get_state(&hbtn2);
	BTN_State_t btn3_state = button_get_state(&hbtn3);
	BTN_State_t btn4_state = button_get_state(&hbtn4);

	Maze_state_TypeDef *pmaze = &maze_state;


	switch(pmaze->maze_state)
	{
	case APP_MAZE_GAMESTATE_POWERUP:

		rng_seed();
		pmaze->maze_state = APP_MAZE_GAMESTATE_INIT;

		break;

	case APP_MAZE_GAMESTATE_INIT:

		uint8_t level =  get_random_number(0,MAX_MAZE_COUNT-1);

		app_maze_init(level);

		pmaze->maze_state = APP_MAZE_GAMESTATE_GAMELOOP;
		break;

	case APP_MAZE_GAMESTATE_GAMELOOP:

		if(btn1_state == BTN_SHORT_PRESS)
		{
			pmaze->maze_state = maze_move_left();
			maze_display_player();
		}
		if(btn2_state == BTN_SHORT_PRESS)
		{
			pmaze->maze_state = maze_move_down();
			maze_display_player();
		}
		if(btn3_state == BTN_SHORT_PRESS)
		{
			pmaze->maze_state = maze_move_right();
			maze_display_player();
		}
		if(btn4_state == BTN_SHORT_PRESS)
		{
			pmaze->maze_state = maze_move_up();
			maze_display_player();
		}

		break;

	case APP_MAZE_GAMESTATE_STRIKE:

		maze_reset_level();
		pmaze->maze_state = APP_MAZE_GAMESTATE_GAMELOOP;

		return GAME_LOOP_STRIKE;

		break;

	case APP_MAZE_GAMESTATE_COMPLETED:

		//reset state back to powerup
		pmaze->maze_state =  APP_MAZE_GAMESTATE_POWERUP;

		return GAME_LOOP_COMPLETED;
		break;

	default:
		break;

	}

	return GAME_LOOP;
}

e_maze_state_t app_maze_step(int8_t dx, int8_t dy)
{
	Maze_state_TypeDef *pmaze = &maze_state;

    if (pmaze == NULL || pmaze->is_finished)
    {
        return APP_MAZE_GAMESTATE_COMPLETED;
    }

    int8_t wall_check_x = (int8_t)pmaze->player_x + dx;
    int8_t wall_check_y = (int8_t)pmaze->player_y + dy;
    int8_t next_x = (int8_t)pmaze->player_x + (dx * 2);
    int8_t next_y = (int8_t)pmaze->player_y + (dy * 2);

    if (next_x < 0 || next_x >= MAZE_SIZE_X || next_y < 0 || next_y >= MAZE_SIZE_Y)
    {
        return APP_MAZE_GAMESTATE_STRIKE; // Hit outer border -> Strike!
    }

    if (mazes[pmaze->maze_level][wall_check_y][wall_check_x] != 0)
    {
        return APP_MAZE_GAMESTATE_STRIKE; // Hit an internal wall -> Strike!
    }

    // store previous player position
    pmaze->player_x_prev = pmaze->player_x;
    pmaze->player_y_prev = pmaze->player_y;

    // store current player position
    pmaze->player_x = (uint8_t)next_x;
    pmaze->player_y = (uint8_t)next_y;

    if (pmaze->player_x == pmaze->finish_x &&
        pmaze->player_y == pmaze->finish_y)
    {
        pmaze->is_finished = 1;
        return APP_MAZE_GAMESTATE_COMPLETED; // Solved!
    }

    return APP_MAZE_GAMESTATE_GAMELOOP;
}

e_maze_state_t maze_move_up(void)
{
	return app_maze_step(0, -1);
}

e_maze_state_t maze_move_down(void)
{
	return app_maze_step(0, 1);
}

e_maze_state_t maze_move_right(void)
{
	return app_maze_step(1, 0);;
}

e_maze_state_t maze_move_left(void)
{
	return app_maze_step(-1, 0);;
}

void maze_reset_level(void)
{
	Maze_state_TypeDef *pmaze = &maze_state;

	uint8_t maze_level = pmaze->maze_level;

	pmaze->start_x = start[maze_level][X];
	pmaze->start_y = start[maze_level][Y];

	pmaze->player_x = start[maze_level][X];
	pmaze->player_y = start[maze_level][Y];

	pmaze->finish_x = finish[maze_level][X];
	pmaze->finish_y = finish[maze_level][Y];

	pmaze->is_finished = 0;

	maze_display_clear();
	maze_display_finish();
	maze_display_player();
}

void maze_display_clear(void)
{
	// Turn off all 36 LEDs
	addr_led_set_color_all(BLACK, 100);
}


void maze_display_finish(void)
{
    Maze_state_TypeDef *pmaze = &maze_state;

    uint8_t led_x;
    uint8_t led_y;

    // Convert 11x11 coordinates to 0-5 grid coordinates
    led_x = pmaze->finish_x / 2;
    led_y = pmaze->finish_y / 2;

    // Calculate linear index (left-to-right, top-to-bottom)
    if (led_x < MAZE_ROW_SIZE && led_y < MAZE_COLLOM_SIZE)
    {
        uint8_t led_index = led_x + (led_y * MAZE_COLLOM_SIZE);
        addr_led_set_color(led_index, FINISH_COLOR, FINISH_BRIGHTNESS);
    }
}

void maze_display_player(void)
{
    Maze_state_TypeDef *pmaze = &maze_state;

    uint8_t led_x;
    uint8_t led_y;

    // clear precious player position
    // Calculate linear index (left-to-right, top-to-bottom)

    // Convert 11x11 coordinates to 0-5 grid coordinates
    led_x = pmaze->player_x_prev / 2;
    led_y = pmaze->player_y_prev / 2;

    if (led_x < MAZE_ROW_SIZE && led_y < MAZE_COLLOM_SIZE)
    {
        uint8_t led_index = led_x + (led_y * MAZE_COLLOM_SIZE);
        addr_led_set_color(led_index, BLACK, 100);
    }

    // Convert 11x11 coordinates to 0-5 grid coordinates
    led_x = pmaze->player_x / 2;
    led_y = pmaze->player_y / 2;

    // Calculate linear index (left-to-right, top-to-bottom)
    if (led_x < MAZE_ROW_SIZE && led_y < MAZE_COLLOM_SIZE)
    {
        uint8_t led_index = led_x + (led_y * MAZE_COLLOM_SIZE);
        addr_led_set_color(led_index, PLAYER_COLOR, PLAYER_BRIGHTNESS);
    }

    // Call your strip update/show function here if addr_led_set_color() only writes to a buffer
}

void app_gameloop_reset(void)
{
	maze_display_clear();
	//reset maze struct
	memset(&maze_state, 0, sizeof(maze_state));

	//TODO make app_led function
	led_rgb_set_color(&hrgb1, LED_BLACK, 100);
}
