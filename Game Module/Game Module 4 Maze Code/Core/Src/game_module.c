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
#include <app_maze_module.h>
#include <adc.h>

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
uint8_t get_dev_addr_from_pos(uint8_t position);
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
	Data_Structure_GameModule_TypeDef *app_data = &game_module_data;
	Game_Data_TypeDef *pgame_data = &game_data;

	app_data->DEV_ADDR					= app_adc_get_dev_addr();

	//todo replace with a function that is the same in all modules
	app_data->GAME_ID_LSB				= (uint8_t)MODULE_ID_MAZE;
	app_data->GAME_ID_MSB				= (uint8_t)(MODULE_ID_MAZE >> 8);

	pgame_data->game_state				= GAME_IDLE;

	app_data->DUMMY_ADDR_1 				= 0x11;	//17
	app_data->DUMMY_ADDR_2 				= 0x22;
	app_data->DUMMY_ADDR_3 				= 0x33;	//51
	app_data->DUMMY_ADDR_4 				= 0x44; //68
	app_data->DUMMY_ADDR_5 				= 0x55;	//85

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

	    	if(app_get_active_module_status() == GAME_STATUS_STANDBY)
			{
	    		//TODO change to app_led
				led_rgb_set_color(&hrgb1, LED_BLUE, 20);

				pgame_data->game_state = GAME_STANDBY;
			}
	    	break;

	    case GAME_STANDBY:

	    	if(app_get_active_module_status() == GAME_STATUS_START)
			{
				//TODO change to app_led
				led_rgb_set_color(&hrgb1, LED_RED, 20);

				app_set_gm_timer();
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

	    	//timeout
//	    	if((app_get_gm_timer_status() == GM_TIMER_FINISHED) |
//			(app_get_active_module_status() == GAME_STATUS_TIMEOUT) |
//			(app_get_active_module_status() == GAME_STATUS_FAILED))
			if((app_get_active_module_status() == GAME_STATUS_TIMEOUT) |
			(app_get_active_module_status() == GAME_STATUS_FAILED))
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
	    	app_set_mm_module_status();

	    	led_rgb_set(&hrgb1, LED_MODE_BLINK, LED_RED, 20, 250, 3, 1, 1);

	    	pgame_data->game_state = GAME_LOOP;

	    	break;

	    case GAME_LOOP_COMPLETED:
	    	//todo add a function that handles completion of the module
	    	//set module to complete
	    	app_set_gm_module_status_complete();
	    	//update mm with gm status
	    	app_set_mm_module_status();

	    	pgame_data->game_state = GAME_SCORESCREEN;

	    	break;

	    case GAME_LOOP_TIMEOUT:

	    	//empty
	    	break;

	    case GAME_SCORESCREEN:

            if(app_get_active_module_status() == GAME_STATUS_IDLE)
            {
				//TODO RESET MODULE BACK TO IDLE
				//TODO STORE DATA USED IN THIS GAME INTO A STRUCTm MAYBE ALSO IN REGISTER
				app_gm_reset_play();
				app_gameloop_reset();
				pgame_data->game_state = GAME_IDLE;
            }

	    	break;

	    default:
	    	break;
	}




}


//TODO old function
//function that gets ss_timer data from main module.
void app_get_timer(void)
{
	i2c_read_IT(MM_SS_TIME_REG, GM_SS_TIME_REG, GM_SS_TIME_SIZE);
}

//TODO old function
//fucntiopn that updates subscribtion to the seven segment display data
// 1 = subscribe
// 0 = unsubscribe
void app_timer_sub(uint8_t sub)
{
	//invalid input
	if(sub != 0 && sub != 1)
		return; //TODO add errorcode


	Data_Structure_GameModule_TypeDef *app_data = &game_module_data;

	uint8_t dev_pos = get_module_position();
	uint8_t write_addr;

	//set seven segment display subscribe bit
	if(sub == 1)
		app_data->GAME_MOD_SUB |= GM_GAME_MOD_SUB_SS_TIME_MASK;
	else
		app_data->GAME_MOD_SUB &= ~GM_GAME_MOD_SUB_SS_TIME_MASK;


	//todo might cause bugs later on
	//loop through GM addresses based on position, *2 because there is a reserved reg between the sub regs.
	write_addr = MM_GAME_MOD_1_SUB_REG + ((dev_pos - 1) * 2);

	// send substribe byte //TODO change the 1 to the correct reg
	i2c_write_IT(write_addr, GM_GAME_MOD_SUB_REG, GM_GAME_MOD_SUB_SIZE);

}

//function that counts down, must be placed inside main()
void app_update_timer_do(void)
{
	uint8_t *app_data	= (uint8_t*)&game_module_data;

	//extract seven segment display subscribe bit
	uint8_t timer_active = app_data[GM_SS_TIME_ACT_REG] | GM_SS_TIME_ACT_MASK;

	if(timer_active == GM_SS_TIME_ACTIVE)
	{
		if(timer_is_flag(T1MS))
		{

			//split
			uint8_t time_ms_lsb = app_data[GM_SS_TIME_MS_LSB_REG];
			uint8_t time_ms_msb = app_data[GM_SS_TIME_MS_MSB_REG] & GM_SS_TIME_MS_MSB_MASK;

			//stitch lsb and msb together
			uint16_t time_ms = time_ms_lsb | (time_ms_msb << 8);
			uint8_t time_s = app_data[GM_SS_TIME_S_REG] & GM_SS_TIME_S_MASK;

			time_s = time_s >> 2;
			uint8_t time_m = app_data[GM_SS_TIME_M_REG];

			if(time_ms == 0 && time_s == 0 && time_m == 0)
			{
				return;
			}
			else if(time_ms == 0 && time_s == 0)
			{
				time_m--;
				time_s = 59;
				time_ms = 999;
			}
			else if(time_ms == 0)
			{
				time_s--;
				time_ms = 999;
			}
			else
			{
				time_ms--;
			}

			//store new ss_time
			app_data[GM_SS_TIME_MS_LSB_REG] = (uint8_t)time_ms;
			app_data[GM_SS_TIME_S_REG] = (time_s << 2) | (time_ms >> 8);
			app_data[GM_SS_TIME_M_REG] = time_m;
		}
	}


}


//set timer from start timer
void app_set_gm_timer(void)
{
	uint8_t *app_data	= (uint8_t*)&game_module_data;

	//set data from start time register in seven segment display register
	app_data[GM_SS_TIME_MS_LSB_REG] = 0;
	app_data[GM_SS_TIME_S_REG] = app_data[GM_START_TIME_S_REG] << 2;
	app_data[GM_SS_TIME_M_REG] = app_data[GM_START_TIME_M_REG];

}

void app_start_gm_timer(void)
{
	uint8_t *app_data	= (uint8_t*)&game_module_data;

	app_data[GM_SS_TIME_ACT_REG] |= (GM_SS_TIME_ACTIVE & GM_SS_TIME_ACT_MASK);


}

void app_stop_gm_timer(void)
{
	uint8_t *app_data	= (uint8_t*)&game_module_data;

	app_data[GM_SS_TIME_ACT_REG] &= ~GM_SS_TIME_ACT_MASK;
}


void app_get_gm_timer(uint8_t *minutes, uint8_t *seconds, uint16_t *milliseconds)
{
	uint8_t *app_data = (uint8_t *)&game_module_data;

	if (minutes != NULL)
	{
		*minutes = app_data[GM_SS_TIME_M_REG];
	}

	if (seconds != NULL)
	{
		*seconds = (app_data[GM_SS_TIME_S_REG] >> 2);
	}

	if (milliseconds != NULL)
	{
		*milliseconds = (uint16_t)app_data[GM_SS_TIME_MS_LSB_REG] |
						(((uint16_t)(app_data[GM_SS_TIME_S_REG] & GM_SS_TIME_MS_MSB_MASK)) << 8);
	}
}

uint8_t app_get_gm_timer_status(void)
{
	uint8_t minutes = 0;
	uint8_t seconds = 0;
	uint16_t milliseconds = 0;

	app_get_gm_timer(&minutes, &seconds, &milliseconds);

	if(minutes != 0)
	{
		return GM_TIMER_MINUTES;
	}
	if(minutes == 0 && seconds != 0)
	{
		return GM_TIMER_SECONDS;
	}
	else if(minutes == 0 && seconds == 0 && milliseconds != 0)
	{
		return GM_TIMER_MILLISECONDS;
	}
	//if the timer hits 0, return timer 0 status
	else if(minutes == 0 && seconds == 0 && milliseconds == 0)
	{
		return GM_TIMER_FINISHED;
	}
	else
	{
		return GM_TIMER_ERROR;
	}

}

void app_reset_gm_start_time(void)
{
	uint8_t *app_data = (uint8_t *)&game_module_data;

	//reset start time register
	memset(&app_data[GM_START_TIME_REG], GM_START_TIME_DEFAULT, GM_START_TIME_SIZE);
}

void app_reset_gm_timer(void)
{
	uint8_t *app_data = (uint8_t *)&game_module_data;

	//reset timer register
	memset(&app_data[GM_SS_TIME_REG], GM_SS_TIME_DEFAULT, GM_SS_TIME_SIZE);
}

void app_get_gm_timer_digits(uint8_t digits[4])
{
	uint8_t *app_data = (uint8_t *)&game_module_data;

	uint8_t minutes = app_data[GM_SS_TIME_M_REG];
	uint8_t seconds = app_data[GM_SS_TIME_S_REG] >> 2;
	uint16_t milliseconds = GM_GET_U16(GM_SS_TIME_MS_LSB_REG);

	// Convert milliseconds (0..999) to two centisecond digits (00..99)
	uint8_t ms_two_digits = (uint8_t)((milliseconds / 10) % 100);

	if (minutes >= 1)
	{
		// MM:SS (at least 1 minute left)
		digits[0] = (minutes / 10) % 10;
		digits[1] = minutes % 10;
		digits[2] = (seconds / 10) % 10;
		digits[3] = seconds % 10;
	}
	else if (seconds >= 1)
	{
		// SS:msms (less than 1 minute, at least 1 second left)
		digits[0] = (seconds / 10) % 10;
		digits[1] = seconds % 10;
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

//get module position, eg, position 1 returns a 1, position 2 returns a 2 ect..
uint8_t get_module_position(void)
{
	Data_Structure_GameModule_TypeDef *app_data = &game_module_data;

	//calculate position based on DEV addr (positions 1-11)
	uint8_t position = (app_data->DEV_ADDR - GAME_MODULE_1_DEV_ADDR) + 1;

	return position;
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

//function that returns the device address of a module based on its position (1-11)
uint8_t get_dev_addr_from_pos(uint8_t position)
{
	//TODO return error out of range
	if(position > MAX_GAME_MODULES)
		return 0;

	uint8_t dev_addr;

	switch(position)
	{
	case 1:
		dev_addr = GAME_MODULE_1_DEV_ADDR;
		break;
	case 2:
		dev_addr = GAME_MODULE_2_DEV_ADDR;
		break;
	case 3:
		dev_addr = GAME_MODULE_3_DEV_ADDR;
		break;
	case 4:
		dev_addr = GAME_MODULE_4_DEV_ADDR;
		break;
	case 5:
		dev_addr = GAME_MODULE_5_DEV_ADDR;
		break;
	case 6:
		dev_addr = GAME_MODULE_6_DEV_ADDR;
		break;
	case 7:
		dev_addr = GAME_MODULE_7_DEV_ADDR;
		break;
	case 8:
		dev_addr = GAME_MODULE_8_DEV_ADDR;
		break;
	case 9:
		dev_addr = GAME_MODULE_9_DEV_ADDR;
		break;
	case 10:
		dev_addr = GAME_MODULE_10_DEV_ADDR;
		break;
	case 11:
		dev_addr = GAME_MODULE_11_DEV_ADDR;
		break;

	}

	return dev_addr;
}


/*
 * returns game status
 *
 */
uint8_t app_get_active_module_status(void)
{
	uint8_t *app_data = (uint8_t *)&game_module_data;

	//return game status
	return app_data[GM_MODULE_STATUS_REG] & GM_MODULE_STATUS_STATUS_MASK;
}


/*!**********************************************************************************
 * @fn		void app_gm_read_ext_rgb_led_color(void)
 *
 * @brief	application function that requests external rgb led value from the main module
 *
 * @note	24bit rgb value
 * 			NOTE:	This is not a blocking function, therefore the rgb data is not
 * 					immediately available after calling this function.
 *
 * @return 	NULL
 *
 ************************************************************************************/
void app_gm_read_ext_rgb_led_color(void)
{
	i2c_read_IT(MM_EXTERNAL_RGB_LED_REG, GM_EXTERNAL_RGB_LED_REG, GM_EXTERNAL_RGB_LED_SIZE);
}

/*!**********************************************************************************
 * @fn		uint32_t app_gm_get_ext_rgb_led_color(void)
 *
 * @brief	application function that returns the external rgb color
 *
 * @note	the external rgb led color data is read from its corresponding register.
 * 			- MM_EXTERNAL_RGB_LED_REG
 *
 * @return 	uint32_t color : 24bit rgb color
 *
 ************************************************************************************/
uint32_t app_gm_get_ext_rgb_led_color(void)
{

	Data_Structure_GameModule_TypeDef *app_data	= &game_module_data;

	//extract individual 8 bit colors from the registers
	uint8_t red = app_data->EXTERNAL_RGB_LED[0];
	uint8_t green = app_data->EXTERNAL_RGB_LED[1];
	uint8_t blue = app_data->EXTERNAL_RGB_LED[2];

	//stitch the individual colors together
	uint32_t color;

	//combine individual rgb colors
	color = ((uint32_t)red << 16) | ((uint32_t)green << 8) | blue;

	return color;
}

void app_gm_reset_ext_rgb_led(void)
{
	uint8_t *app_data = (uint8_t *)&game_module_data;

	memset(&app_data[GM_EXTERNAL_RGB_LED_REG], GM_EXTERNAL_RGB_LED_DEFAULT, GM_EXTERNAL_RGB_LED_SIZE);
}

//function that reads the strike register from the mm and saves them in gm register
//used after a crash or accidental restart
void app_read_mm_strike(void)
{

}

// function that adds a strike to the register counter
void app_gm_strike_add(void)
{
	uint8_t *app_data = (uint8_t *)&game_module_data;

	//extract current strikes from the register
	uint8_t strikes = app_data[GM_MODULE_STATUS_REG] & GM_MODULE_STATUS_STRIKES_MASK;

	//add one strike
	strikes += 1 << 4;

	//store new strikes value
	app_data[GM_MODULE_STATUS_REG] = (strikes & GM_MODULE_STATUS_STRIKES_MASK) | (app_data[GM_MODULE_STATUS_REG] & GM_MODULE_STATUS_STATUS_MASK);
}

//function that sends the module status register to the mm to update the strikes.
void app_set_mm_module_status(void)
{
	//get physical module position
	uint8_t pos = get_module_position();

	//determain register based on physical module position
	uint8_t write_addr = MM_MODULE_1_STATUS_REG + ((pos - 1) * MM_MODULE_STATUS_SIZE);

	i2c_write_IT(write_addr, GM_GAME_STATUS_REG, GM_GAME_STATUS_SIZE);
}


//gets current strikes from the register
uint8_t app_get_gm_strike(void)
{
	uint8_t *app_data = (uint8_t *)&game_module_data;

	//extract strikes from the registers
	uint8_t strikes = (app_data[GM_MODULE_STATUS_REG] & GM_MODULE_STATUS_STRIKES_MASK) >> 4;

	return strikes;
}

//gets total strikes from the register
uint8_t app_get_gm_total_strikes(void)
{
	uint8_t *app_data = (uint8_t *)&game_module_data;

	//extract strikes from the registers
	uint8_t strikes = (app_data[GM_GAME_STATUS_REG] & GM_GAME_STATUS_STRIKE_MASK) >> 4;

	return strikes;
}

//reset current strike counter in register
void app_gm_reset_strikes(void)
{

	uint8_t *app_data = (uint8_t *)&game_module_data;

	//reset current strike counter.
	app_data[GM_MODULE_STATUS_REG] &= GM_MODULE_STATUS_STATUS_MASK;

}

void app_gm_reset_max_strikes(void)
{
        uint8_t *app_data = (uint8_t *)&game_module_data;
        //reset max strikes register.
        memset(&app_data[GM_MAX_STRIKES_REG], GM_MAX_STRIKES_DEFAULT, GM_MAX_STRIKES_SIZE);
}

//set module complete status in module status register
void app_set_gm_module_status_complete(void)
{
	uint8_t *app_data = (uint8_t *)&game_module_data;

	//set module status to completed
	app_data[GM_MODULE_STATUS_REG] = (app_data[GM_MODULE_STATUS_REG] & GM_MODULE_STATUS_STRIKES_MASK) | (GM_MODULE_STATUS_STATUS_COMPLETED & GM_MODULE_STATUS_STATUS_MASK);

}


uint8_t app_get_gm_max_strikes(void)
{
	uint8_t *app_data = (uint8_t *)&game_module_data;

	return app_data[GM_MAX_STRIKES_REG];
}

void app_reset_gm_level(void)
{
        uint8_t *app_data = (uint8_t *)&game_module_data;
        //reset level register
        memset(&app_data[GM_LEVEL_REG], GM_LEVEL_DEFAULT, GM_LEVEL_SIZE);
}

void app_reset_gm_difficulty(void)
{
        uint8_t *app_data = (uint8_t *)&game_module_data;
        //reset difficulty register
        memset(&app_data[GM_GAME_MOD_DIFF_REG], GM_GAME_MOD_DIFF_DEFAULT, GM_GAME_MOD_DIFF_SIZE);
}
void app_reset_gm_subscription(void)
{
        uint8_t *app_data = (uint8_t *)&game_module_data;
        //reset subscription register
        memset(&app_data[GM_GAME_MOD_SUB_REG], GM_GAME_MOD_SUB_DEFAULT, GM_GAME_MOD_SUB_SIZE);
}
//function that resets all registers to default values ready for the next game.
void app_gm_reset_play(void)
{
        app_gm_reset_ext_rgb_led();
        app_gm_reset_strikes();
        app_gm_reset_max_strikes();
        app_reset_gm_start_time();
        app_reset_gm_timer();
        app_reset_gm_level();
        app_reset_gm_difficulty();
        app_reset_gm_subscription();
        memset(&game_data, 0, sizeof(game_data));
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

void app_communication_test(void)
{
	i2c_write_IT(MM_DUMMY_ADDR_6_REG, GM_DUMMY_ADDR_3_REG, 1);
}

void app_communication_test2(void)
{
	if(game_module_data.DUMMY_ADDR_5 != 0x55)
		HAL_GPIO_TogglePin(User_LED_1_GPIO_Port, User_LED_1_Pin);

	uint8_t game_status = game_module_data.GAME_STATUS & GM_GAME_STATUS_STATUS_PLAYING;
	uint16_t difficulty = game_module_data.GAME_MOD_DIFF_LSB + (game_module_data.GAME_MOD_DIFF_MSB << 8);


	if(game_status == GAME_STANDBY && difficulty != 0)
	{
		led_rgb_set_color(&hrgb1, LED_BLUE, 20);
	}
	else
	{
		led_rgb_set_color(&hrgb1, LED_BLACK, 20);
	}
}
