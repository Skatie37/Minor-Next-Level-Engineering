/*
 * game_module.c
 *
 *  Created on: 19 sep 2026
 *      Author: A_Wil
 */



#include "string.h"

#include <game_module.h>
#include <i2c_slave.h>
#include <timer.h>
#include <app_game_module.h>
#include <adc.h>
#include <gm_register.h>

//for testing
#include <led.h>
#include <addr_led.h>
extern RGB_HandleTypeDef hrgb1;


extern uint8_t RxTxBufferHeader[MAX_QUEUE_SIZE_1][HEADER_FRAME_SIZE];
extern uint8_t RxTxBuffer[MAX_QUEUE_SIZE_1][MAX_BUFFER_SIZE];
extern uint8_t RxTxQueCounter;
extern bool NewDataFlag;

uint8_t comm_process_counter = 0;

Data_Structure_GameModule_TypeDef game_module_data = {0};
Game_Data_TypeDef game_data = {0};


/***************************************************
 * LOCAL FUNCTION DEFINES
 *************************************************/

uint8_t get_module_position(void);
uint8_t get_pos_from_dev_addr(uint8_t dev_addr);
void app_gm_reset_play(void);



void gm_process_comm_do(void)
{
	if(NewDataFlag == false)
	{
		return;
	}

	uint8_t *pBufferHeader = (uint8_t*)&RxTxBufferHeader[comm_process_counter];
	uint8_t *pBuffer = (uint8_t*)&RxTxBuffer[comm_process_counter];

	bool is_master_write =  (((pBufferHeader[RW_INFO_REG] & RW_MASK) == RW_SET_WRITE) &&
			 ((pBufferHeader[RW_INFO_REG] & MSTR_DATA_MASK) == MSTR_DATA));
	bool is_slave_read = 	(((pBufferHeader[RW_INFO_REG] & RW_MASK) == RW_SET_READ) &&
			 ((pBufferHeader[RW_INFO_REG] & MSTR_DATA_MASK) != MSTR_DATA));

	//is the data in the buffer an i2c write from the master, process the data.
	if(is_master_write)
	{
		//select address to store data in
		uint8_t target_addr = pBufferHeader[RW_ADDR_REG];

		uint8_t* pDestination = (uint8_t*)&game_module_data + target_addr;
		uint16_t size = ((uint16_t)pBufferHeader[DATA_SIZE_MSB_REG] << 8) | pBufferHeader[DATA_SIZE_LSB_REG];

		//check if the size is
		if(size <= MAX_BUFFER_SIZE)
		{
			memcpy(pDestination, pBuffer, size);
		}
		else
		{
			return;//return error
		}
	}
	//is the data in the buffer an i2c read from the slave, process the data.
	else if(is_slave_read)
	{
		//select address to store data in
		uint8_t target_addr = pBufferHeader[W_TO_R_FROM_ADDR_REG];

		uint8_t* pDestination = (uint8_t*)&game_module_data + target_addr;
		uint16_t size = ((uint16_t)pBufferHeader[DATA_SIZE_MSB_REG] << 8) | pBufferHeader[DATA_SIZE_LSB_REG];

		if(size <= MAX_BUFFER_SIZE)
		{
			memcpy(pDestination, pBuffer, size);
		}
		else
		{
			return;//return error
		}
	}

	comm_process_counter++;
	if (comm_process_counter >= MAX_QUEUE_SIZE_1)
	{
		comm_process_counter = 0;
	}

	if(comm_process_counter == RxTxQueCounter)
		NewDataFlag = false;
}


//temp here, for easy access while making the function
uint8_t i2c_queue_counter = 0;
uint8_t i2c_queue_handle_counter = 0;

uint8_t RxTxHeaderQueue[MAX_QUEUE_SIZE_2][HEADER_FRAME_SIZE];
uint8_t RxTxBufferQueue[MAX_QUEUE_SIZE_2][MAX_BUFFER_SIZE];

//function that handles the i2c messaged that are stored in the queue, ready to be send
void gm_handle_i2c_queue_do(void)
{
	// change i2c_it functions to store the data in a que

	// requirements
	/*
	 * - MAXQUESIZE define
	 * - que counter that counts amount of messages waiting
	 * - que handle counter that points to the current message to be send
	 * - array that stores data to be send (tx only?) so it is not overwritten before it is send.
	 * - array that stores the header data
	 *
	 * - this function handles the interrupt (remove it from the IT function)
	 *
	 *
	 */

}


void app_gm_init(void)
{
	Game_Data_TypeDef *pgame_data = &game_data;

	gm_reg_set_dev_addr(app_adc_get_dev_addr());

	gm_reg_set_game_id(MODULE_ID_BUTTON);

	pgame_data->game_state				= GAME_IDLE;

	gm_reg_reset_dummy_addr_all();

	//init i2c communication
	i2c_init();
}

uint8_t app_adc_get_dev_addr(void)
{
	uint16_t adc_val = 0;

	adc_read_all(&adc_val);

	if(adc_val > ADC_DEV_ADDR_1_LOWER_LIMIT)
	{
		return GAME_MODULE_1_DEV_ADDR;
	}
	else if(adc_val > ADC_DEV_ADDR_2_LOWER_LIMIT)
	{
		return GAME_MODULE_2_DEV_ADDR;
	}
	else if(adc_val > ADC_DEV_ADDR_3_LOWER_LIMIT)
	{
		return GAME_MODULE_3_DEV_ADDR;
	}
	else if(adc_val > ADC_DEV_ADDR_4_LOWER_LIMIT)
	{
		return GAME_MODULE_4_DEV_ADDR;
	}
	else if(adc_val > ADC_DEV_ADDR_5_LOWER_LIMIT)
	{
		return GAME_MODULE_5_DEV_ADDR;
	}
	else
	{
		//return error
		return 0;
	}
}


//TODO decide on the gametick duration (most likely 10MS)
void app_gameloop_do(void)
{
	Game_Data_TypeDef *pgame_data = &game_data;
	GAME_State_t current_state = pgame_data->game_state;

	switch (current_state)
	{
	    case GAME_IDLE:

	    	if(gm_reg_get_module_status_status() == GAME_STATUS_STANDBY)
			{
	    		//TODO change to app_led
				led_rgb_set_color(&hrgb1, LED_BLUE, 20);

				pgame_data->game_state = GAME_STANDBY;
			}
	    	break;

	    case GAME_STANDBY:

	    	if(gm_reg_get_module_status_status() == GAME_STATUS_START)
			{
				//TODO change to app_led
				led_rgb_set_color(&hrgb1, LED_RED, 20);

				timer_t start_time = gm_reg_get_start_time();
				gm_reg_set_ss_time(start_time);

				app_start_gm_timer();

				pgame_data->game_state = GAME_INIT;
			}
	    	break;

	    case GAME_INIT:

	    	pgame_data->game_state = GAME_LOOP;



	    	//TODO move to app_maze_module.c
	    	//todo temp level 0



	    	//set external led
	    	//set level dependant on external led?

	    	//set timer
	    	//start timer

	    	//start game loop

	    	break;

	    case GAME_LOOP:

	    	pgame_data->game_state = app_gameloop();

			if((gm_reg_get_module_status_status() == GAME_STATUS_TIMEOUT) |
			(gm_reg_get_module_status_status() == GAME_STATUS_FAILED))
	    	{
	    		pgame_data->game_state = GAME_SCORESCREEN;
	    		led_rgb_set(&hrgb1, LED_MODE_IDLE, LED_VIOLET, 40, 0, 0, 0, 0);
	    	}
	    	else if(pgame_data->game_state == GAME_LOOP_COMPLETED)
			{
				//do something that
				pgame_data->game_state = GAME_LOOP_COMPLETED;
				led_rgb_set_color(&hrgb1, LED_GREEN, 40);
			}
	    	else if(pgame_data->game_state == GAME_LOOP_STRIKE)
	    	{
	    		//empty
	    	}


	    	break;

	    case GAME_LOOP_STRIKE:
	    	//todo add a function that handles the strike

	    	app_gm_strike_add();
	    	//update module status (this includes strikes)
	    	gm_reg_write_module_status();

	    	led_rgb_set(&hrgb1, LED_MODE_PULSE, LED_RED, 20, 250, 3, 1, 1);

	    	pgame_data->game_state = GAME_LOOP;

	    	break;

	    case GAME_LOOP_COMPLETED:
	    	//todo add a function that handles completion of the module
	    	//set module to complete
	    	gm_reg_set_module_status_status(GM_MODULE_STATUS_STATUS_COMPLETED);
	    	//update mm with gm status
	    	gm_reg_write_module_status();

	    	pgame_data->game_state = GAME_SCORESCREEN;

	    	break;

	    case GAME_LOOP_TIMEOUT:

	    	//empty
	    	break;

	    case GAME_SCORESCREEN:

	    	if(gm_reg_get_module_status_status() == GAME_STATUS_IDLE)
	    	{
	    		//TODO RESET MODULE BACK TO IDLE
	    		//TODO STORE DATA USED IN THIS GAME INTO A STRUCTm MAYBE ALSO IN REGISTER

	    		app_gm_reset_play();

	    		memset(&game_data, 0, sizeof(game_data));

	    		app_gameloop_reset();

	    		pgame_data->game_state = GAME_IDLE;
	    	}

	    	break;

	    default:
	    	break;
	}
}

//function that counts down, must be placed inside main()
void app_update_timer_do(void)
{
	if(gm_reg_get_ss_time_status_active() != GM_SS_TIME_STATUS_ACTIVE)
		return;

	if(timer_is_flag(T1MS))
	{

		timer_t ss_time = gm_reg_get_ss_time();

		if(ss_time.milliseconds == 0 && ss_time.seconds == 0 && ss_time.minutes == 0)
		{
			return;
		}
		else if(ss_time.milliseconds == 0 && ss_time.seconds == 0)
		{
			ss_time.minutes--;
			ss_time.seconds = 59;
			ss_time.milliseconds = 999;
		}
		else if(ss_time.milliseconds == 0)
		{
			ss_time.seconds--;
			ss_time.milliseconds = 999;
		}
		else
		{
			ss_time.milliseconds--;
		}

		//store new ss_time
		gm_reg_set_ss_time(ss_time);
	}
}


void app_start_gm_timer(void)
{
	gm_reg_set_ss_time_status_active(1);
}

void app_stop_gm_timer(void)
{
	gm_reg_set_ss_time_status_active(0);
}


uint8_t app_get_gm_timer_status(void)
{
	timer_t timer = gm_reg_get_ss_time();

	if(timer.minutes != 0)
	{
		return GM_TIMER_MINUTES;
	}
	if(timer.minutes == 0 && timer.seconds != 0)
	{
		return GM_TIMER_SECONDS;
	}
	else if(timer.minutes == 0 && timer.seconds == 0 && timer.milliseconds != 0)
	{
		return GM_TIMER_MILLISECONDS;
	}
	//if the timer hits 0, return timer 0 status
	else if(timer.minutes == 0 && timer.seconds == 0 && timer.milliseconds == 0)
	{
		return GM_TIMER_FINISHED;
	}
	else
	{
		return GM_TIMER_ERROR;
	}

}


void app_get_gm_timer_digits(uint8_t digits[4])
{
	timer_t timer = gm_reg_get_ss_time();

	// Convert milliseconds (0..999) to two centisecond digits (00..99)
	uint8_t ms_two_digits = (uint8_t)((timer.milliseconds / 10) % 100);

	if (timer.minutes >= 1)
	{
		// MM:SS (at least 1 minute left)
		digits[0] = (timer.minutes / 10) % 10;
		digits[1] = timer.minutes % 10;
		digits[2] = (timer.seconds / 10) % 10;
		digits[3] = timer.seconds % 10;
	}
	else if (timer.seconds >= 1)
	{
		// SS:msms (less than 1 minute, at least 1 second left)
		digits[0] = (timer.seconds / 10) % 10;
		digits[1] = timer.seconds % 10;
		digits[2] = (ms_two_digits / 10) % 10;
		digits[3] = ms_two_digits % 10;
	}
	else
	{
		// 00:msms (less than 1 second left)
		digits[0] = 0;
		digits[1] = 0;
		digits[2] = (ms_two_digits / 10) % 10;
		digits[3] = ms_two_digits % 10;
	}
}

// get module position, eg, position 1 returns a 1, position 2 returns a 2 etc.
uint8_t get_module_position(void)
{
	uint8_t dev_addr = gm_reg_get_dev_addr();

	if (dev_addr < GAME_MODULE_1_DEV_ADDR || dev_addr >= (GAME_MODULE_1_DEV_ADDR + MAX_GAME_MODULES))
		return 0;

	// calculate position based on DEV addr (positions 1-11)
	return (dev_addr - GAME_MODULE_1_DEV_ADDR) + 1;
}

//function that returns the module position based on the device address.
uint8_t get_pos_from_dev_addr(uint8_t dev_addr)
{
    if (dev_addr < GAME_MODULE_1_DEV_ADDR || dev_addr > GAME_MODULE_11_DEV_ADDR)
    {
        return 0; // Invalid device address
    }

    return (dev_addr - GAME_MODULE_1_DEV_ADDR) + 1;
}


// function that adds a strike to the register counter
void app_gm_strike_add(void)
{
	uint8_t strikes = gm_reg_get_module_status_strikes();

	if (strikes < (GM_MODULE_STATUS_STRIKE_MASK >> GM_MODULE_STATUS_STRIKE_POS))
	{
		gm_reg_set_module_status_strikes(strikes + 1);
	}
}


//function that resets all registers to default values ready for the next game.
void app_gm_reset_play(void)
{

	gm_reg_reset_external_led_color();
	gm_reg_reset_module_status();
	gm_reg_reset_max_strikes();
	gm_reg_reset_start_time();
	gm_reg_reset_ss_time();
	gm_reg_reset_ss_time_status();
	gm_reg_reset_level();
	gm_reg_reset_game_mod_diff();
	gm_reg_reset_game_mod_sub();

}


// Call this once to generate a rng seed
void rng_seed(void)
{
    srand(HAL_GetTick());
}

// Returns a pseudo-random number between min and max (inclusive)
uint32_t get_random_number(uint32_t min, uint32_t max)
{
    return (rand() % (max - min + 1)) + min;
}
