/*
 * app_game_module.c
 *
 *  Created on: 28 nov 2026
 *      Author: A_Wil
 */


#include <app_game_module.h>
#include "general_settings.h"
#include "button.h"
#include "timer.h"
#include <gm_register.h>

//for testing
#include <led.h>
extern RGB_HandleTypeDef hrgb1;

extern LED_HandleTypeDef hled1;
extern LED_HandleTypeDef hled2;
extern LED_HandleTypeDef hled3;
extern LED_HandleTypeDef hled4;

extern BTN_HandleTypeDef hbtn1;						//button handler
extern BTN_HandleTypeDef hbtn2;						//button handler
extern BTN_HandleTypeDef hbtn3;						//button handler
extern BTN_HandleTypeDef hbtn4;						//button handler


const uint8_t level[EXT_LED_COLORS_COUNT][MAX_STRIKES][COLOR_BUTTON_COUNT] =
{
	// External LED Color YELLOW
	{
		{ 2, 0, 3, 1 }, // 0 strikes
		{ 0, 3, 1, 2 }, // 1 strike
		{ 3, 1, 2, 0 }, // 2 strikes
		{ 0, 2, 1, 3 }, // 3 strikes
		{ 1, 0, 3, 2 }, // 4 strikes
		{ 3, 2, 0, 1 }  // 5 strikes
	},
	// External LED Color RED
	{
		{ 1, 3, 2, 0 }, // 0 strikes
		{ 3, 0, 1, 2 }, // 1 strike
		{ 0, 2, 3, 1 }, // 2 strikes
		{ 2, 1, 0, 3 }, // 3 strikes
		{ 3, 2, 1, 0 }, // 4 strikes
		{ 0, 3, 2, 1 }  // 5 strikes
	},
	// External LED Color GREEN
	{
		{ 3, 0, 2, 1 }, // 0 strikes
		{ 0, 1, 3, 2 }, // 1 strike
		{ 2, 3, 1, 0 }, // 2 strikes
		{ 1, 2, 0, 3 }, // 3 strikes
		{ 2, 0, 1, 3 }, // 4 strikes
		{ 1, 3, 0, 2 }  // 5 strikes
	},
	// External LED Color BLUE
	{
		{ 0, 3, 1, 2 }, // 0 strikes
		{ 2, 1, 3, 0 }, // 1 strike
		{ 1, 0, 2, 3 }, // 2 strikes
		{ 3, 2, 0, 1 }, // 3 strikes
		{ 0, 1, 2, 3 }, // 4 strikes
		{ 2, 3, 1, 0 }  // 5 strikes
	}
};

simsays_gamedata_TypeDef game_data_ss = {0};

static uint16_t seq_idle_repeat_timer_ms = SEQ_IDLE_REPEAT_MS;
static uint8_t  seq_playing = 0;
static uint8_t  seq_play_idx = 0;
static uint8_t  seq_playback_state = 0;         // 0 = trigger LED, 1 = wait for LED finish, 2 = pause delay
static uint16_t seq_playback_pause_timer_ms = 0;

/********************************************
 * LOCAL FUNCTION DEFINES
 ********************************************/
void simonsays_init(void);
void set_gamestate(app_state_Enum gamestate);
app_state_Enum get_gamestate(void);


void set_gamestate(app_state_Enum gamestate)
{
	simsays_gamedata_TypeDef *pgame_data = &game_data_ss;

	pgame_data->gamestate = gamestate;
}

app_state_Enum get_gamestate(void)
{
	simsays_gamedata_TypeDef *pgame_data = &game_data_ss;

	return pgame_data->gamestate;
}

void simonsays_init(void)
{
	simsays_gamedata_TypeDef *pgame_data = &game_data_ss;

	// randomize the sequence lenght
	uint8_t sequence_lenght = get_random_number(MIN_SEQUENCE_LENGHT, MAX_SEQUENCE_LENGHT);

	// store sequence lenght
	pgame_data->sequence_lenght = sequence_lenght;
	pgame_data->sequence_stage = 1;
	pgame_data->sequence_current = 0;

	//fill sequence[] with random colors
	for(uint8_t i = 0; i < sequence_lenght; i++)
	{
		uint8_t random_color = get_random_number(0, COLOR_BUTTON_COUNT-1);

		pgame_data->sequence[i] = random_color;
	}

	/*
	 * tie external led color to a number and set it in the gamedata struct
	 */
	led_color_t led_color = gm_reg_get_external_led_color();

	uint32_t color = (led_color.red << 16) | (led_color.green << 8) | led_color.blue;




	switch(color)
	{
	case LED_YELLOW:
		pgame_data->ext_led_color_num = EXT_LED_YELLOW_NUM;
		break;
	case LED_RED:
		pgame_data->ext_led_color_num = EXT_LED_RED_NUM;
		break;
	case LED_GREEN:
		pgame_data->ext_led_color_num = EXT_LED_GREEN_NUM;
		break;
	case LED_BLUE:
		pgame_data->ext_led_color_num = EXT_LED_BLUE_NUM;
		break;
	}



}

// Helper to map button color ID (0..3) to its LED handle
static LED_HandleTypeDef* get_button_led(uint8_t color_id)
{
	switch (color_id)
	{
		case Y_BUTTON: return &hled1;
		case R_BUTTON: return &hled2;
		case G_BUTTON: return &hled3;
		case B_BUTTON: return &hled4;
		default:       return NULL;
	}
}

// Call once whenever you want to start (or restart) playing the current sequence stage
void play_sequence_start(void)
{
	seq_playing                 = 1;
	seq_play_idx                = 0;
	seq_playback_state          = 0;
	seq_playback_pause_timer_ms = 0;
}

// Call continuously in APP_GAMESTATE_GAMELOOP
// Returns 1 while sequence is playing, 0 when finished
uint8_t play_sequence(void)
{
	simsays_gamedata_TypeDef *pgame_data = &game_data_ss;

	if (seq_playing == 0)
	{
		return 0;
	}

	// Guard against empty stage
	if (pgame_data->sequence_stage == 0)
	{
		seq_playing = 0;
		return 0;
	}

	LED_HandleTypeDef *hled = get_button_led(pgame_data->sequence[seq_play_idx]);

	switch (seq_playback_state)
	{
	// Trigger the current LED in the sequence
	case 0:
//todo dimi changes
		if(hled->channel == TIM_CHANNEL_3)
			led_set(hled, LED_MODE_BLINK, SEQ_LED_BRIGHTNESS_WHITE, SEQ_LED_DURATION_MS, 1, 0, 0);
		else
			led_set(hled, LED_MODE_BLINK, SEQ_LED_BRIGHTNESS, SEQ_LED_DURATION_MS, 1, 0, 0);

		seq_playback_state = 1;
		break;

	// Wait until led_do() finishes the blink and returns the LED to LED_MODE_IDLE
	case 1:
		if (hled == NULL || hled->mode == LED_MODE_IDLE)
		{
			seq_playback_pause_timer_ms = SEQ_GAP_DURATION_MS;
			seq_playback_state          = 2;
		}
		break;

	case 2: // Short pause between LEDs so back-to-back identical colors are visually distinct
		if (timer_is_flag(T1MS))
		{
			if (seq_playback_pause_timer_ms > 0)
			{
				seq_playback_pause_timer_ms--;
			}

			if (seq_playback_pause_timer_ms == 0)
			{
				seq_play_idx++;

				if (seq_play_idx >= pgame_data->sequence_stage)
				{
					// Entire sequence for this stage has finished playing
					seq_playing        = 0;
					seq_playback_state = 0;
					return 0;
				}
				else
				{
					// Advance to next LED in the sequence
					seq_playback_state = 0;
				}
			}
		}
		break;

		default:
			seq_playing = 0;
			return 0;
	}

	return 1;
}


GAME_State_t app_gameloop(void)
{
	simsays_gamedata_TypeDef *pgame_data = &game_data_ss;
	app_state_Enum gamestate = get_gamestate();

	//TODO replace with app_button functions
	BTN_State_t btn1_state = button_get_state(&hbtn1);
	BTN_State_t btn2_state = button_get_state(&hbtn2);
	BTN_State_t btn3_state = button_get_state(&hbtn3);
	BTN_State_t btn4_state = button_get_state(&hbtn4);

	switch(gamestate)
	{
	/************************************************
	* GAMESTATE POWERUP
	************************************************/
	case APP_GAMESTATE_POWERUP:
		rng_seed();
		set_gamestate(APP_GAMESTATE_INIT);
		break;

	/************************************************
	* GAMESTATE INIT
	************************************************/
	case APP_GAMESTATE_INIT:

		simonsays_init();

		//turn on first led in the sequence
		if(pgame_data->sequence[0] == Y_BUTTON)
			led_set(&hled1, LED_MODE_IDLE, SEQ_LED_BRIGHTNESS_WHITE, 0, 0, 0, 0);
		if(pgame_data->sequence[0] == R_BUTTON)
			led_set(&hled2, LED_MODE_IDLE, SEQ_LED_BRIGHTNESS, 0, 0, 0, 0);
		if(pgame_data->sequence[0] == G_BUTTON)
			led_set(&hled3, LED_MODE_IDLE, SEQ_LED_BRIGHTNESS, 0, 0, 0, 0);
		if(pgame_data->sequence[0] == B_BUTTON)
			led_set(&hled4, LED_MODE_IDLE, SEQ_LED_BRIGHTNESS, 0, 0, 0, 0);

		set_gamestate(APP_GAMESTATE_GAMELOOP);

		break;

	/************************************************
	* GAMESTATE GAMELOOP
	************************************************/
	case APP_GAMESTATE_GAMELOOP:


		// While the button LED sequence is playing, keep the idle timer reset and ignore buttons
		if (play_sequence() == 1)
		{
			seq_idle_repeat_timer_ms = SEQ_IDLE_REPEAT_MS;
//			break;
		}

		uint8_t strikes = gm_reg_get_game_status_strikes();

		// Count down 10 seconds of inactivity while waiting for player input
		if((pgame_data->sequence_stage > 1) || (strikes != 0))
		{
			if (timer_is_flag(T1MS))
			{
				if (seq_idle_repeat_timer_ms > 0)
				{
					seq_idle_repeat_timer_ms--;
				}

				if (seq_idle_repeat_timer_ms == 0)
				{
					// Reset partial player input and replay the current stage sequence
					pgame_data->sequence_current = 0;
					seq_idle_repeat_timer_ms     = SEQ_IDLE_REPEAT_MS;
					play_sequence_start();
					break;
				}
			}
		}


		if(btn1_state == BTN_SHORT_PRESS)
		{
			//set button pressed in data
			pgame_data->button_pressed = Y_BUTTON;

		}
		if(btn2_state == BTN_SHORT_PRESS)
		{
			//set button pressed in data
			pgame_data->button_pressed = R_BUTTON;
		}
		if(btn3_state == BTN_SHORT_PRESS)
		{
			//set button pressed in data
			pgame_data->button_pressed = G_BUTTON;
		}
		if(btn4_state == BTN_SHORT_PRESS)
		{
			//set button pressed in data
			pgame_data->button_pressed = B_BUTTON;
		}

		//if any button is short pressed
		if((btn1_state == BTN_SHORT_PRESS) ||
			(btn2_state == BTN_SHORT_PRESS) ||
			(btn3_state == BTN_SHORT_PRESS) ||
			(btn4_state == BTN_SHORT_PRESS))
		{
			//read strikes from main module on button press

			//update current strikes
			pgame_data->current_strikes = gm_reg_get_game_status_strikes();

			//check correct answer
			uint8_t ext_led_num = pgame_data->ext_led_color_num;
			uint8_t curr_strikes = pgame_data->current_strikes;
			uint8_t seq_counter = pgame_data->sequence_current;
			uint8_t seq_color = pgame_data->sequence[seq_counter];
			uint8_t btn_pressed = pgame_data->button_pressed;

			// Check the level lookup table for the expected button press
			if (level[ext_led_num][curr_strikes][seq_color] == btn_pressed)
			{
				// Correct button press
				pgame_data->sequence_current++;

				// Check if the player has entered all steps for the current stage
				if (pgame_data->sequence_current >= pgame_data->sequence_stage)
				{
					// Check if the entire Simon Says sequence has been completed
					if (pgame_data->sequence_stage >= pgame_data->sequence_lenght)
					{
						set_gamestate(APP_GAMESTATE_COMPLETED);
					}
					else
					{
						// Unlock the next step in the sequence and replay from the beginning
						pgame_data->sequence_stage++;
						pgame_data->sequence_current = 0;
						play_sequence_start();
					}
				}
			}
			else
			{
				// Wrong button press: reset progress, replay sequence, and trigger strike state
				pgame_data->sequence_current = 0;
				play_sequence_start();
				set_gamestate(APP_GAMESTATE_STRIKE);
			}

		}



		break;

	/************************************************
	* GAMESTATE STRIKE
	************************************************/
	case APP_GAMESTATE_STRIKE:


		set_gamestate(APP_GAMESTATE_GAMELOOP);

		return GAME_LOOP_STRIKE;
		break;

	/************************************************
	* GAMESTATE COMPLETED
	************************************************/
	case APP_GAMESTATE_COMPLETED:


		//reset state back to powerup
		set_gamestate(APP_GAMESTATE_POWERUP);

		return GAME_LOOP_COMPLETED;
		break;

	}


	return GAME_LOOP;

}

void app_gameloop_reset(void)
{

	//TODO reset gamerelated things here
	led_rgb_set_color(&hrgb1, LED_BLACK, 100);
	led_set(&hled1, LED_MODE_IDLE, 0, 0, 0, 0, 0);
	led_set(&hled2, LED_MODE_IDLE, 0, 0, 0, 0, 0);
	led_set(&hled3, LED_MODE_IDLE, 0, 0, 0, 0, 0);
	led_set(&hled4, LED_MODE_IDLE, 0, 0, 0, 0, 0);

	//reset game struct

	set_gamestate(APP_GAMESTATE_POWERUP);
}

