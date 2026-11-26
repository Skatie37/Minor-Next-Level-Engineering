/*
 * app_button_module.c
 *
 *  Created on: 27 okt 2026
 *      Author: A_Wil
 */

#include "game_module.h"
#include "general_settings.h"
#include "app_addr_led.h"
#include "app_button_module.h"
#include "button.h"

//for testing
#include <led.h>
extern RGB_HandleTypeDef hrgb1;

extern BTN_HandleTypeDef hbtn1;						//button handler
static app_btn_state_Enum gamestate = APP_BUTTON_GAMESTATE_IDLE;
static app_btn_gamedata_TypeDef gamedata = {0};


/*
 * 1. Button press
 * 2. Button color
 * 3. External LED color
 * 4. Strip color
 * 5. Seven segment display digit
 */

const app_btn_level_TypeDef app_btn_levels[APP_BUTTON_TOTAL_LEVELS] = {
    { APP_BTN_S_PRESS, APP_BLUE, 	APP_RED,	0x00, 0x00 }, // Level 0
    { APP_BTN_S_PRESS, APP_YELLOW,	APP_BLUE,	0x00, 0x00 }, // Level 1
    { APP_BTN_S_PRESS, APP_RED,		APP_GREEN,	0x00, 0x00 }, // Level 2
    { APP_BTN_S_PRESS, APP_PURPLE,	APP_BLUE,	0x00, 0x00 }, // Level 3
    { APP_BTN_L_PRESS, APP_BLUE,	APP_PURPLE,	APP_BLUE,	0x00 }, // Level 4
    { APP_BTN_L_PRESS, APP_PURPLE,	APP_GREEN,	APP_YELLOW,	0x00 }, // Level 5
    { APP_BTN_L_PRESS, APP_GREEN,	APP_BLUE,	APP_BLUE,	0x00 }, // Level 6
    { APP_BTN_L_PRESS, APP_RED,		APP_YELLOW, APP_RED,	0x00 }, // Level 7
    { APP_BTN_L_PRESS, APP_YELLOW,	APP_RED,	APP_PURPLE, APP_SS_1 }, // Level 8
    { APP_BTN_L_PRESS, APP_YELLOW,	APP_RED,	APP_RED,	APP_SS_9 },  // Level 9
    { APP_BTN_L_PRESS, APP_PURPLE,	APP_YELLOW, APP_BLACK,	APP_SS_EVEN}, // Level 10
    { APP_BTN_L_PRESS, APP_BLUE,	APP_GREEN,	APP_GREEN,	APP_SS_7}  // Level 11
};

const app_btn_level_TypeDef *pcurrent_level = NULL;

/********************************************
 * LOCAL FUNCTION DEFINES
 ********************************************/
void correct_answer(void);
void wrong_answer(void);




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

	//TODO delay untill there is a communication que
	HAL_Delay(20);
	app_gm_read_ext_rgb_led_color();

}

void app_button_gameloop(void)
{
	  BTN_State_t btn1_state = button_get_state(&hbtn1);


	switch(gamestate)
	{
	/************************************************
	* BUTTON GAMESTATE IDLE
	************************************************/
	case APP_BUTTON_GAMESTATE_IDLE:

		//read active status
		uint8_t game_status = app_get_active_status();

		//wait for discovery message
		if(game_status == GAME_STATUS_START)
		{
			gamestate = APP_BUTTON_GAMESTATE_INIT;
			led_rgb_set_color(&hrgb1, LED_RED, 20);
		}

		//TODO TEMP, FOR TESTING PURPOSES
		  if(btn1_state == BTN_SHORT_PRESS)
		  {
//			  HAL_GPIO_TogglePin(LED1_GPIO_Port, LED1_Pin);
			  app_communication_test();
			  gamestate = APP_BUTTON_GAMESTATE_INIT;

//			  app_ss_timer_sub(1);

		  }
		  else if(btn1_state == BTN_LONG_PRESS)
		  {
//			  HAL_GPIO_TogglePin(LED2_GPIO_Port, LED2_Pin);
//			  HAL_GPIO_TogglePin(LED3_GPIO_Port, LED3_Pin);

//			  app_ss_timer_sub(0);
		  }

		break;

	/************************************************
	* BUTTON GAMESTATE INIT
	************************************************/
	case APP_BUTTON_GAMESTATE_INIT:


		app_button_init();
		//TODO set level (DATA FROM MAIN MODULE)
		pcurrent_level = &app_btn_levels[2];

		if(pcurrent_level->btnled_color == APP_RED)
			app_addr_led_set_button_color_red();
		else if(pcurrent_level->btnled_color == APP_BLUE)
			app_addr_led_set_button_color_blue();
		else if(pcurrent_level->btnled_color == APP_GREEN)
			app_addr_led_set_button_color_green();

		//TODO set max strikes (DATA FROM MAIN MODULE)
		gamedata.max_strikes = 5;


		//TODO set button color (based on pcurrent_level->btnled_color)


		//TODO TEMP LED RESET
//		HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, RESET);
//		HAL_GPIO_WritePin(LED3_GPIO_Port, LED3_Pin, RESET);

		if(app_gm_get_ext_rgb_led_color() == LED_YELLOW)
		{
			gamestate = APP_BUTTON_GAMESTATE_GAMELOOP;
			HAL_GPIO_TogglePin(User_LED_1_GPIO_Port, User_LED_1_Pin);
		}

		break;

	/************************************************
	* BUTTON GAMESTATE GAMELOOP
	************************************************/
	case APP_BUTTON_GAMESTATE_GAMELOOP:

		  if(btn1_state == BTN_SHORT_PRESS)
		  {
			  if(pcurrent_level->btn_press_dur == APP_BTN_S_PRESS)
			  {
				  //store input data
				  correct_answer();
			  }
			  else
			  {
				  //store input data
				  wrong_answer();
			  }

		  }
		  else if(btn1_state == BTN_LONG_PRESS)
		  {
			  if(pcurrent_level->btn_press_dur != APP_BTN_L_PRESS)
			  {
				  //store input data
				  wrong_answer();
			  }
			  else
			  {
				  //TODO set ledstrip (based on pcurrent_level->ledstrip_color)
				  app_addr_led_set_strip_color_green();

			  }

		  }

		  else if(btn1_state == BTN_LONG_RELEASED)
		  {
			  ////TODO set ss display (CHANGE APP_BLACK AND APP_SS_0 WITH VALUES RECEIVED FROM MAIN MODULE)
			  //compare level values with live data values from the main module
			  if(pcurrent_level->ext_rgb_led_color == APP_BLACK && pcurrent_level->ext_ss_digits == APP_SS_0)
			  {
				  //store input data
				  correct_answer();
			  }
			  else
			  {
				  //store input data
				  wrong_answer();
			  }
		  }

		break;
	}



}


void correct_answer(void)
{
	//TODO SET GREEN INDICATOR LED
	//TODO SEND DATA TO MAIN MODULE OF CORRECT ANSWER (MODULE DONE)

	//TODO TEMP LED SET

}

void wrong_answer(void)
{
	//TODO SET STRIKE LED (RED BLINKING)
	//TODO SEND DATA TO MAIN MODULE OF A STRIKE

	//TODO TEMP LEDSET
//	HAL_GPIO_WritePin(LED3_GPIO_Port, LED3_Pin, SET);
}
