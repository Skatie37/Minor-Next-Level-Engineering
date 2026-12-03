/*
 * app_button_module.c
 *
 *  Created on: 27 okt 2026
 *      Author: A_Wil
 */

#include <app_game_module.h>
#include "general_settings.h"
#include "app_addr_led.h"
#include <button.h>
#include <gm_register.h>
#include <game_module.h>

//for testing
#include <led.h>
extern RGB_HandleTypeDef hrgb1;

extern BTN_HandleTypeDef hbtn1;						//button handler

/*
 * 1. Button press
 * 2. Button color
 * 3. External LED color
 * 4. Strip color
 * 5. Seven segment display digit
 */


//ext led colors:			BTN colors:
// RED		3				BLUE
// BLUE		2				YELLOW
// GREEN 	2				RED
// YELLOW	2				GREEN
//


const button_level_TypeDef app_btn_levels[APP_BUTTON_TOTAL_LEVELS] =
{
    { APP_BTN_S_PRESS, APP_BLUE, 	APP_RED,	0x00, 0x00 }, // Level 0
    { APP_BTN_S_PRESS, APP_YELLOW,	APP_BLUE,	0x00, 0x00 }, // Level 1
    { APP_BTN_S_PRESS, APP_RED,		APP_GREEN,	0x00, 0x00 }, // Level 2
    { APP_BTN_S_PRESS, APP_GREEN,	APP_BLUE,	0x00, 0x00 }, // Level 3
//    { APP_BTN_L_PRESS, APP_BLUE,	APP_PURPLE,	APP_BLUE,	0x00 }, // Level 4
//    { APP_BTN_L_PRESS, APP_PURPLE,	APP_GREEN,	APP_YELLOW,	0x00 }, // Level 5
//    { APP_BTN_L_PRESS, APP_GREEN,	APP_BLUE,	APP_BLUE,	0x00 }, // Level 6
    { APP_BTN_L_PRESS, APP_RED,		APP_YELLOW, APP_RED,	APP_SS_9 }, // Level 7
    { APP_BTN_L_PRESS, APP_YELLOW,	APP_RED,	APP_PURPLE, APP_SS_1 }, // Level 8
    { APP_BTN_L_PRESS, APP_RED,		APP_BLUE,	APP_RED,	APP_SS_9 },  // Level 9
    { APP_BTN_L_PRESS, APP_GREEN,	APP_YELLOW, APP_BLACK,	APP_SS_EVEN}, // Level 10
    { APP_BTN_L_PRESS, APP_BLUE,	APP_GREEN,	APP_GREEN,	APP_SS_7}  // Level 11
};

const release_action_TypeDef release_action[APP_RELEASE_EVENTS]=
{
	{APP_BLACK, APP_SS_1},
	{APP_RED, APP_SS_4},
	{APP_GREEN, APP_SS_5},
	{APP_BLUE, APP_SS_8},
	{APP_YELLOW, APP_SS_9},
	{APP_PURPLE, APP_SS_EVEN},
	{APP_WHITE, APP_SS_ODD},
};


const button_level_TypeDef *pcurrent_level = NULL;

buttnn_gamedata_TypeDef button_gamedata = {0};

/********************************************
 * LOCAL FUNCTION DEFINES
 ********************************************/
void app_button_init(void);
const button_level_TypeDef* select_level(void);
const release_action_TypeDef* select_release_action(void);


static app_btn_state_Enum gamestate = APP_BUTTON_GAMESTATE_POWERUP;

void app_button_init(void)
{
	//send interrupt to main module to signal we are plugged in?
/*
 * send interrupt to main module to signal we are plugged in to send:
 * - Game module ID
 * - Game module position
 * - subscribe to 3V3
 * - subscribe to 5V
 * - interrupt
 * - subscribe to Seven segment display
 * - request external RGB led
 *
 */


	pcurrent_level = select_level();

	//TODO delay untill there is a communication que
	HAL_Delay(20);


}

// Returns a pointer to a randomly selected level matching ext_led_color
// (or a fallback default level if no match is found)
const button_level_TypeDef* select_level(void)
{
	led_color_t led_color = gm_reg_get_external_led_color();

    uint32_t color = (led_color.red << 16) | (led_color.green << 8) | led_color.blue;

    uint8_t matching_indices[APP_BUTTON_TOTAL_LEVELS];
    uint8_t match_count = 0;

    // Collect levels that match external led color
    for (uint8_t i = 0; i < APP_BUTTON_TOTAL_LEVELS; i++)
    {
        if (app_btn_levels[i].ext_rgb_led_color == color)
        {
            matching_indices[match_count++] = i;
        }
    }

    // Pick a random level from the matching levels
    if (match_count > 0)
    {
        uint32_t rand_level = get_random_number(0, (uint32_t)(match_count - 1));
        uint8_t chosen_level = matching_indices[rand_level];
        return &app_btn_levels[chosen_level];
    }

    // return level 0 (empty) if no level match was found
    return &app_btn_levels[0];
}

const release_action_TypeDef* select_release_action(void)
{
	uint8_t random_num = get_random_number(0, APP_RELEASE_EVENTS - 1);

	return &release_action[random_num];
}


GAME_State_t app_gameloop(void)
{
	  BTN_State_t btn1_state = button_get_state(&hbtn1);

	  buttnn_gamedata_TypeDef *pgamedata = &button_gamedata;

	switch(gamestate)
	{
	/************************************************
	* BUTTON GAMESTATE POWERUP
	************************************************/
	case APP_BUTTON_GAMESTATE_POWERUP:
		rng_seed();
		gamestate = APP_BUTTON_GAMESTATE_INIT;
		break;

	/************************************************
	* BUTTON GAMESTATE INIT
	************************************************/
	case APP_BUTTON_GAMESTATE_INIT:

		app_button_init();

		if(pcurrent_level->btnled_color == APP_RED)
			app_addr_led_set_button_color_red();
		else if(pcurrent_level->btnled_color == APP_BLUE)
			app_addr_led_set_button_color_blue();
		else if(pcurrent_level->btnled_color == APP_GREEN)
			app_addr_led_set_button_color_green();
		else if(pcurrent_level->btnled_color == APP_YELLOW)
			app_addr_led_set_button_color_yellow();

		gamestate = APP_BUTTON_GAMESTATE_GAMELOOP;

		break;

	/************************************************
	* BUTTON GAMESTATE GAMELOOP
	************************************************/
	case APP_BUTTON_GAMESTATE_GAMELOOP:

		  if(btn1_state == BTN_SHORT_PRESS)
		  {
			  if(pcurrent_level->btn_press_dur == APP_BTN_S_PRESS)
			  {
				  gamestate = APP_BUTTON_GAMESTATE_COMPLETED;
			  }
			  else
			  {
				  gamestate =  APP_BUTTON_GAMESTATE_STRIKE;
			  }

		  }
		  else if(btn1_state == BTN_LONG_PRESS)
		  {

			  if(pcurrent_level->btn_press_dur == APP_BTN_L_PRESS)
			  {
				  //this is where we randomize a color for the ledstrip
				  pgamedata->pcurrent_release_action = select_release_action();

				  uint32_t ledstrip_color = pgamedata->pcurrent_release_action->strip_color;

				  app_addr_led_set_strip_color(ledstrip_color);

			  }
			  else
			  {
				  gamestate =  APP_BUTTON_GAMESTATE_STRIKE;
			  }

		  }

		  //cannot enter this state if the game requires a short press
		  else if(btn1_state == BTN_LONG_RELEASED && pcurrent_level->btn_press_dur == APP_BTN_L_PRESS)
		  {
			  ////TODO set ss display (CHANGE APP_BLACK AND APP_SS_0 WITH VALUES RECEIVED FROM MAIN MODULE)
			  //compare level values with live data values from the main module

			  //seven segment display digits (4 digits)
			  uint8_t timer_digits[4];
			  //flag if a nonzero has been found
			  uint8_t nonzero_flag = 0;
			  // completed (1) or failed (0)
			  uint8_t completed = 0;

			  app_get_gm_timer_digits(timer_digits);

			  //loop through all digits
			  for(uint8_t i = 0; i < 4; i++)
			  {
				  // checks all zeros on the left side of the display and ignores them.
				  // set nonzero flag to 1 if a nonzero digit has been found
				  if(timer_digits[i] == 0 && nonzero_flag == 0)
				  {
					  continue;
				  }

				  nonzero_flag = 1;

//				  uint8_t required_digit = pcurrent_level->ext_ss_digits;
				  uint8_t required_digit = pgamedata->pcurrent_release_action->release_action;

				  uint8_t digit = timer_digits[i];

				  //if the button needs to be released when an even digit is on the display
				  if(required_digit == APP_SS_EVEN)
				  {
					  if((digit % 2) == 0)
					  {
						  completed = 1;
						  break;
					  }
				  }
				  //if the button needs to be released when an uneven digit is on the display
				  else if(required_digit == APP_SS_ODD)
				  {
					  if((digit % 2) != 0)
					  {
						  completed = 1;
						  break;
					  }
				  }
				  //if the button needs to be released at an exact digit, and does so
				  else if(required_digit == digit)
				  {
					  //correct answer
					  completed = 1;
					  break;
				  }
			  }


			  if(completed == 1)
			  {
				  gamestate = APP_BUTTON_GAMESTATE_COMPLETED;
			  }
			  else
			  {
				  gamestate = APP_BUTTON_GAMESTATE_STRIKE;
			  }
		  }

		break;

	case APP_BUTTON_GAMESTATE_STRIKE:

		app_addr_led_set_strip_color_black();

		//reset the required release action
		pgamedata->pcurrent_release_action = select_release_action();

		gamestate =  APP_BUTTON_GAMESTATE_GAMELOOP;

		return GAME_LOOP_STRIKE;
		break;

	case APP_BUTTON_GAMESTATE_COMPLETED:

		//todo turn off leds?
		app_addr_led_set_button_color_black();
		app_addr_led_set_strip_color_black();

		//reset state back to powerup
		gamestate =  APP_BUTTON_GAMESTATE_POWERUP;

		return GAME_LOOP_COMPLETED;
		break;

	}


	return GAME_LOOP;

}

void app_gameloop_reset(void)
{
	app_addr_led_set_button_color_black();
	app_addr_led_set_strip_color_black();
	led_rgb_set_color(&hrgb1, LED_BLACK, 100);

	gamestate = APP_BUTTON_GAMESTATE_POWERUP;
}
