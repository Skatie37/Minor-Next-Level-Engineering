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

//for testing
#include <led.h>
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
	//init i2c communication
	i2c_init();

	Data_Structure_GameModule_TypeDef *app_data = &game_module_data;
	Game_Data_TypeDef *pgame_data = &game_data;

	//TODO TEMP device address, this needs to be read from a resistor on the connector plate
	app_data->DEV_ADDR					= MODULE_DEV_ADDR;

	app_data->GAME_ID_LSB				= (uint8_t)MODULE_ID_COLORMIXER;
	app_data->GAME_ID_MSB				= (uint8_t)(MODULE_ID_COLORMIXER >> 8);

	pgame_data->game_state				= GAME_IDLE;

	app_data->DUMMY_ADDR_1 				= 0x11;	//17
	app_data->DUMMY_ADDR_2 				= 0x22;
	app_data->DUMMY_ADDR_3 				= 0x33;	//51
	app_data->DUMMY_ADDR_4 				= 0x44; //68
	app_data->DUMMY_ADDR_5 				= 0x55;	//85
}

//TODO decide on the gametick duration (most likely 10MS)
void app_gameloop_do(void)
{
	Game_Data_TypeDef *pgame_data = &game_data;
	GAME_State_t current_state = pgame_data->game_state;

	switch (current_state)
	{
	    case GAME_IDLE:

	    	if(app_get_active_status() == GAME_STATUS_STANDBY)
			{
	    		//TODO change to app_led
				led_rgb_set_color(&hrgb1, LED_BLUE, 20);

				pgame_data->game_state = GAME_STANDBY;
			}
	    	break;

	    case GAME_STANDBY:

	    	if(app_get_active_status() == GAME_STATUS_START)
			{
				//TODO change to app_led
				led_rgb_set_color(&hrgb1, LED_RED, 20);

				pgame_data->game_state = GAME_INIT;
			}
	    	break;

	    case GAME_INIT:
	    	break;

	    case GAME_LOOP:
	    	break;

	    case GAME_SCORESCREEN:
	    	break;

	    default:
	    	break;
	}




}



//function that gets ss_timer data from main module.
void app_get_timer(void)
{
	i2c_read_IT(MM_SS_TIME_REG, GM_SS_TIME_REG, GM_SS_TIME_SIZE);
}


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


	//loop through GM addresses based on position, *2 because there is a reserved reg between the sub regs.
	write_addr = MM_GAME_MOD_1_SUB_REG + ((dev_pos - 1) * 2);

	// send substribe byte //TODO change the 1 to the correct reg
	i2c_write_IT(write_addr, GM_GAME_MOD_SUB_REG, GM_GAME_MOD_SUB_SIZE);

}

//function that counts down, must be placed inside main()
void app_update_timer_do(void)
{
	Data_Structure_GameModule_TypeDef *app_data = &game_module_data;

	//extract game active bit
	uint8_t game_active = app_data->GAME_STATUS & GM_GAME_STATUS_ACTIVE_MASK;

	//extract seven segment display subscribe bit
	uint8_t ss_time_sub = app_data->GAME_MOD_SUB & GM_GAME_MOD_SUB_SS_TIME_MASK;

	if(ss_time_sub == SS_TIME_SUBSCIBED && game_active == GAME_STATUS_START)
	{
		if(timer_is_flag(T1MS))
		{

			//split
			uint8_t time_ms_lsb = app_data->SS_TIME[0];
			uint8_t time_ms_msb = app_data->SS_TIME[0 + GM_SS_TIME_MS_LSB_SIZE] & GM_SS_TIME_MS_MSB_MASK;

			//stitch lsb and msb together
			uint16_t time_ms = time_ms_lsb | (time_ms_msb << 8);
			uint8_t time_s = app_data->SS_TIME[0 + GM_SS_TIME_MS_LSB_SIZE] & GM_SS_TIME_S_MASK;
			time_s = time_s >> 2;
			uint8_t time_m = app_data->SS_TIME[0 + GM_SS_TIME_MS_LSB_SIZE + GM_SS_TIME_S_SIZE];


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
			app_data->SS_TIME[0] = (uint8_t)time_ms;
			app_data->SS_TIME[0 + GM_SS_TIME_MS_LSB_SIZE] = (time_s << 2) | (time_ms >> 8);
			app_data->SS_TIME[0 + GM_SS_TIME_MS_LSB_SIZE + GM_SS_TIME_S_SIZE] = time_m;

		}
	}


}

void ss_timer_ms(void)
{

}


//get module position, eg, position 1 returns a 1, position 2 returns a 2 ect..
uint8_t get_module_position(void)
{
	Data_Structure_GameModule_TypeDef *app_data = &game_module_data;

	//calculate position based on DEV addr (positions 1-11)
	uint8_t position = (app_data->DEV_ADDR - GAME_MODULE_1_DEV_ADDR) + 1;

	return position;
}


/*
 * returns game status
 *
 */
uint8_t app_get_active_status(void)
{
	Data_Structure_GameModule_TypeDef *app_data = &game_module_data;

	//return game status
	return app_data->GAME_STATUS;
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


void app_communication_test(void)
{
	i2c_write_IT(MM_DUMMY_ADDR_6_REG, GM_DUMMY_ADDR_3_REG, 1);
}

void app_communication_test2(void)
{
	if(game_module_data.DUMMY_ADDR_5 != 0x55)
		HAL_GPIO_TogglePin(User_LED_1_GPIO_Port, User_LED_1_Pin);

	uint8_t game_status = game_module_data.GAME_STATUS & GM_GAME_STATUS_ACTIVE_MASK;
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
