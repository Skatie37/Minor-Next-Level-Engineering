/*
 * main_module.c
 *
 *  Created on: 19 sep 2026
 *      Author: A_Wil
 */



#include "string.h"
#include "stdlib.h"
#include "stdbool.h"

#include <general_settings.h>
#include <main_module.h>
#include <mm_register.h>
#include <i2c_master.h>
#include <timer.h>
#include <app_ss_display.h>
#include <st7789.h>

//temp
#include <button.h>
extern BTN_HandleTypeDef hbtn1;
extern BTN_HandleTypeDef hbtn2;
extern BTN_HandleTypeDef hbtn3;
extern BTN_HandleTypeDef hbtn4;


extern uint8_t RxTxBufferHeader[MAX_QUEUE_SIZE][HEADER_FRAME_SIZE];
extern uint8_t RxTxBuffer[MAX_QUEUE_SIZE][MAX_BUFFER_SIZE];
extern uint8_t QueCounter;
extern bool NewDataFlag;

uint8_t comm_process_counter = 0;

Data_Structure_MainModule_TypeDef main_module_data = {0};
Header_Frame_TypeDef header_frame = {0};
Game_Data_TypeDef game_data = {0};

extern I2C_HandleTypeDef hi2c1;


/*
 * levels
 *
 * - start time
 * - strikes before game ends
 * - module count
 * - module ID [MAX_GAME_MODULES]
 * - module difficulty [MAX_GAME_MODULES]
 * - external led count
 * - external led difficulty
 */

Level_TypeDef levels[6] =
{
	{{0}},
    {{3,0}, 3, 1, {MODULE_ID_MAZE}, {1}, 1, 1}, // Level 1
    {{5,0}, 3, 2, {MODULE_ID_BUTTON, MODULE_ID_MAZE},	{1,1}, 1, 1}, // Level 2
    {{5,0}, 3, 3, {MODULE_ID_BUTTON, MODULE_ID_BUTTON, MODULE_ID_MAZE},{1,1,1}, 1, 1}, // Level 3
    {{5,0}, 3, 4, {MODULE_ID_BUTTON, MODULE_ID_BUTTON, MODULE_ID_MAZE, MODULE_ID_SIMONSAYS},	{1,1,1,1}, 1, 1}, // Level 4
    {{5,0}, 3, 5, {MODULE_ID_BUTTON, MODULE_ID_BUTTON, MODULE_ID_MAZE, MODULE_ID_SIMONSAYS, MODULE_ID_COLORMIXER},	{1,1,1,1,1}, 1, 1} // Level 5

};


/*****************************************
 * LOCAL FUNCTION DEFINES
 ****************************************/
static uint8_t get_module_id_reg_offset(uint8_t dev_address);
bool map_level_modules(Level_TypeDef *active_level, uint8_t connected_modules[MAX_GAME_MODULES], uint16_t missing_modules[MAX_GAME_MODULES], uint8_t *missing_count);
void rng_seed(void);



void app_mm_init(void)
{
	Data_Structure_MainModule_TypeDef *pdata		= &main_module_data;
	Game_Data_TypeDef *pgame_data					= &game_data;

	//TODO temp dev addr
	pdata->DEV_ADDR 					= MODULE_DEV_ADDR;

	pdata->DUMMY_ADDR_1 				= 0x11;
	pdata->DUMMY_ADDR_2					= 0x22;
	pdata->DUMMY_ADDR_3 				= 0x33;
	pdata->DUMMY_ADDR_4 				= 0x44;
	pdata->DUMMY_ADDR_5					= 0x55;
	pdata->DUMMY_ADDR_6 				= 0x66;

	/********************************
	 * GAMELOOP STATE
	 **********************************/
	pgame_data->game_state = GAME_STARTUP;

	app_set_3v3_pwr_rail(get_dev_addr_from_pos(1));
	app_set_3v3_pwr_rail(get_dev_addr_from_pos(2));
	app_set_3v3_pwr_rail(get_dev_addr_from_pos(3));
	app_set_3v3_pwr_rail(get_dev_addr_from_pos(4));

}

void mm_process_comm_do(void)
{
	if(NewDataFlag == false)
	{
		return;
	}

	uint8_t *pBufferHeader = (uint8_t*)&RxTxBufferHeader[comm_process_counter];
	uint8_t *pBuffer = (uint8_t*)&RxTxBuffer[comm_process_counter];

	bool is_slave_write =  (((pBufferHeader[RW_INFO_REG] & RW_MASK) == RW_SET_WRITE) &&
			 ((pBufferHeader[RW_INFO_REG] & MSTR_DATA_MASK) != MSTR_DATA));
	bool is_master_read = 	(((pBufferHeader[RW_INFO_REG] & RW_MASK) == RW_SET_READ) &&
			 ((pBufferHeader[RW_INFO_REG] & MSTR_DATA_MASK) == MSTR_DATA));

	//is the data in the buffer an i2c write from the master, process the data.
	if(is_slave_write)
	{
		//select address to store data in
		uint8_t target_addr = pBufferHeader[RW_ADDR_REG];

		uint8_t* pDestination = (uint8_t*)&main_module_data + target_addr;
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
	else if(is_master_read)
	{
		//select address to store data in
		uint8_t target_addr = pBufferHeader[W_TO_R_FROM_ADDR_REG];

		uint8_t* pDestination = (uint8_t*)&main_module_data + target_addr;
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
	if (comm_process_counter >= MAX_QUEUE_SIZE)
	{
		comm_process_counter = 0;
	}

	if(comm_process_counter == QueCounter)
		NewDataFlag = false;
}

//Blocking function
//TODO rename to app_mm_get_conn_modules
void app_mm_scan_modules(void)
{
	Data_Structure_MainModule_TypeDef *app_data	= &main_module_data;

	uint16_t connected_modules_mask = 0;

	HAL_StatusTypeDef status;

	//scan all the game modules for their position
	for(uint8_t i = 0; i < MAX_GAME_MODULES; i++)
	{
		uint8_t device_address = GAME_MODULE_1_DEV_ADDR + i;

		status = HAL_I2C_IsDeviceReady(&hi2c1, (device_address << 1), 5, 10);

		if(status == HAL_OK)
		{
			//store connected modules as a bitmask
			connected_modules_mask |= ((uint16_t)0x01 << i);
		}
	}

	//split the connected modules into lsb and msb.
	app_data->CONN_MOD_LSB = (uint8_t)connected_modules_mask & 0xFF;
	app_data->CONN_MOD_MSB = (uint8_t)(connected_modules_mask >> 8);

	//TODO ADD CHECK FOR IF NO MODULE IS READY
}



uint16_t app_get_conn_modules_mask(void)
{
	uint8_t *app_data	= (uint8_t*)&main_module_data;

	uint16_t connected_modules_mask_lsb = app_data[MM_CONN_MOD_LSB_REG];
	uint16_t connected_modules_mask_msb = app_data[MM_CONN_MOD_MSB_REG] & MM_CONN_MOD_MSB_MASK;

	uint16_t connected_modules = (connected_modules_mask_msb << 8) | connected_modules_mask_lsb;

	return connected_modules;
}

/********************************
 * GAME LOOP
 *******************************/
void app_gameloop_do(void)
{
	Game_Data_TypeDef *pgame_data = &game_data;
//	Level_TypeDef *plevel = levels;

	GAME_State_t current_state = pgame_data->game_state;

	//TODO test variable
	static uint8_t test_ss_num = 0;

	switch (current_state)
	{
	    case GAME_IDLE:

	    	BTN_State_t btn1_state = button_get_state(&hbtn1);
	    	BTN_State_t btn2_state = button_get_state(&hbtn2);
	    	BTN_State_t btn3_state = button_get_state(&hbtn3);
	    	BTN_State_t btn4_state = button_get_state(&hbtn4);

	    	if(btn1_state == BTN_SHORT_PRESS)
	    	{

	    		//TODO this is a placeholder levelselect
//	    		pgame_data->level = levels[test_ss_num - 1]; //plevel[test_ss_num - 1];
	    		app_set_mm_level(test_ss_num);

	    		//TODO make a function that sets all level data to the main module registers

	    		mm_reg_set_max_strikes(pgame_data->level.max_strikes);

	    		app_set_mm_game_status(GAME_INIT_LEVEL_SETUP);
//	    		pgame_data->game_state = GAME_INIT_LEVEL_SETUP;

	    	}
	    	if(btn2_state == BTN_SHORT_PRESS)
			{
	    		if(test_ss_num < 5)
	    			test_ss_num++;

	    		app_ss_display_set_numbers(test_ss_num, 0);
			}
	    	if(btn3_state == BTN_SHORT_PRESS)
			{
	    		if(test_ss_num != 0)
	    			test_ss_num--;

	    		app_ss_display_set_numbers(test_ss_num, 0);
			}
	    	if(btn4_state == BTN_SHORT_PRESS)
			{

			}

	    	//TODO temporary system reset
	    	if(btn1_state == BTN_LONG_PRESS)
	    	{
	  		  HAL_GPIO_WritePin(User_LED_1_GPIO_Port, User_LED_1_Pin, SET);
	  		  HAL_GPIO_WritePin(Device_Power_EN_GPIO_Port, Device_Power_EN_Pin, RESET);
	    	}

	        break;



	    case GAME_INIT_LEVEL_SETUP:
	        // Handle level selection setup
	    	/*
	    	 * - What GMs are in this level
	    	 * - Howmany GMs are in this level?
	    	 * - Level selected
	    	 * - Level difficulty
	    	 * - enable all 3V3 rails
	    	 * - app_ss_display_set_start_time()
	    	 *
	    	 * -
	    	 */

    		/************************************************
    		 * INITIALIZE LEVEL
    		 *****************************************/
    		//get rng seed
    		rng_seed();

    		//set random rgb led and store it in game struct
    		app_set_mm_ext_rgb_led_random_play();


//	    	TODO tidy this up
//	    	enable all 3v3 power rails (to power the microcontroller)
	    	app_set_3v3_pwr_rail(GAME_MODULE_1_DEV_ADDR);
	    	app_set_3v3_pwr_rail(GAME_MODULE_2_DEV_ADDR);
	    	app_set_3v3_pwr_rail(GAME_MODULE_3_DEV_ADDR);
	    	app_set_3v3_pwr_rail(GAME_MODULE_4_DEV_ADDR);
	    	app_set_3v3_pwr_rail(GAME_MODULE_5_DEV_ADDR);
	    	//TODO temp 5v enable
	    	app_set_5v_pwr_rail(GAME_MODULE_1_DEV_ADDR);
	    	app_set_5v_pwr_rail(GAME_MODULE_2_DEV_ADDR);
	    	app_set_5v_pwr_rail(GAME_MODULE_3_DEV_ADDR);
	    	app_set_5v_pwr_rail(GAME_MODULE_4_DEV_ADDR);
	    	app_set_5v_pwr_rail(GAME_MODULE_5_DEV_ADDR);
	    	HAL_Delay(1000);

	    	app_set_mm_start_time();
	    	app_ss_display_display_start_time();
	    	// set GM ID's in gamedata struct
	    	// set GM count in gamedata struct

	    	app_set_mm_game_status(GAME_INIT_DISCOVERY);

	        break;

	    case GAME_INIT_DISCOVERY:

//	    	btn4_state = button_get_state(&hbtn4);


			uint16_t conn_mod_mask = app_get_conn_modules_mask();

			//loop through all module slots
			for(uint8_t i = 0; i < MAX_GAME_MODULES; i++)
			{
				//if a module is connected
				if((conn_mod_mask >> i) & 0x01)
				{
					Game_Data_TypeDef *pgame_data = &game_data;
					//read the connected game module ID
					uint16_t mod_id = app_get_game_module_id(get_dev_addr_from_pos(i+1));

					//store mod_id in game struct at the position it is connected in
					pgame_data->connected_modules[i] = mod_id;
				}
				else
				{
					//store empty module
					pgame_data->connected_modules[i] = 0;
				}
			}

				//check if the modules specified in pgame_data->level->game_module_ID are present
				// check this in pgame_data->connected_modules one by one


				//no?
				// make a variable with what modules are missing
				// send standby msg to game modules that are connected

				// yes?
				// put them in the correct position in pgame_data->level->game_module_ID
				// send standby message to game modules that are connected

				// read button input for start signal
				// button press detected?
				// pgame_data->game_state = GAME_INIT_CONFIGURE;

			uint16_t missing_modules[MAX_GAME_MODULES] = {0};
			uint8_t missing_count = 0;

			uint8_t error = map_level_modules(&pgame_data->level, pgame_data->connected_modules, missing_modules, &missing_count);

			//update

			if(timer_is_flag(T1S))
			{

				app_set_gm_module_status_play(GAME_STATUS_STANDBY);

				//if no modules are missing
				if(error == 0)
				{
					app_set_mm_game_status(GAME_INIT_CONFIGURE);
					//small delay to give GM time to configure
					HAL_Delay(100);//todo change to state where we wait for confirmation from all active modules in play to give the ready signal
				}
				// if modules are missing
				else
				{
					// empty
				}
			}

	    	//scan connected modules
	    	//scan what module ID's all connected modules have
	    	// store module ID's in connected_modules[MAX_GAME_MODULES];
	        break;

	    case GAME_INIT_CONFIGURE:
	        // Configure connected modules for the selected level

	    	//read status of the modules selected to be played in the level
	    	//if its good, continue like normal.
	    	//else, return to GAME_INIT_DISCOVERY
	    	btn1_state = button_get_state(&hbtn1);
	    	btn2_state = button_get_state(&hbtn2);
	    	btn3_state = button_get_state(&hbtn3);
	    	btn4_state = button_get_state(&hbtn4);

	    	//loop through selected game modules in the level
	    	for(uint8_t i = 0; i < MAX_GAME_MODULES; i++)
	    	{
	    		if(pgame_data->level.game_module_ID[i] != 0)
	    		{
	    			uint8_t status;

//	    			app_read_gm_game_status(i+1);
	    			status = app_get_gm_module_status(i+1);

	    			//if the required module is not present in standby mode, return to discovery state
	    			if(status != GAME_STATUS_STANDBY)
	    			{
	    				app_set_mm_game_status(GAME_INIT_DISCOVERY);
	    			}
	    		}
	    	}


	    	if((btn1_state == BTN_SHORT_PRESS) ||
	    		(btn2_state == BTN_SHORT_PRESS) ||
				(btn3_state == BTN_SHORT_PRESS) ||
				(btn4_state == BTN_SHORT_PRESS))
			{

	    		app_set_mm_game_status(GAME_LOOP);

	    		//send external rgb led
	    		app_set_gm_ext_rgb_led_play();

	    		app_set_gm_level_play();
	    		//send starting time
				//TODO add start timer trigger on gm side to enable timer when GAME_STATUS_START is called
				app_set_gm_start_time_play();

				//set max amount of strikes before the game ends
				app_set_gm_max_strikes_play();

	    		//TODO add a reset option to diff setting
	    		//send difficulty to active modules
	    		app_set_gm_difficulty_play();

	    		//start the ss display timer
	    		app_ss_display_show();
	    		app_ss_display_start_timer();

	    		//send game start signal to modules currently in play
	    		app_set_gm_module_status_play(GAME_STATUS_START);

			}

	        break;

	    case GAME_LOOP:
	        // Main active gameplay logic

	    	//check strikes against max strikes
	    	static uint8_t strikes = 0;
	    	static uint8_t new_strikes = 0;
	    	static uint8_t update_strikes = 0;

	    	//get combined strikes of modules currently in play
	    	strikes = app_get_gm_strike_play();

	    	if(strikes != new_strikes)
	    	{
	    		if(strikes == 1)
	    		{
	    			ST7789_DrawFilledCircle(50, 50, 25, RED);
	    		}
	    		if(strikes == 2)
				{
					ST7789_DrawFilledCircle(100, 50, 25, RED);
				}
	    		if(strikes == 3)
				{
					ST7789_DrawFilledCircle(150, 50, 25, RED);
				}
	    		new_strikes = strikes;
	    	}


	    	//if the timer hits 0, end the game on all modules
	    	if(app_ss_display_get_mm_timer_status() == MM_TIMER_FINISHED)
	    	{
	    		app_set_gm_module_status_play(GAME_STATUS_TIMEOUT);

	    		app_set_mm_game_status(GAME_SCORESCREEN);
	    	}

	    	//check if combined strikes of modules in play equals strikes required to end the game
	    	else if(strikes >= mm_reg_get_max_strikes())
	    	{
	    		app_ss_display_stop_timer();

	    		app_set_gm_module_status_play(GAME_STATUS_FAILED);

	    		app_set_mm_game_status(GAME_SCORESCREEN);
	    	}

	    	// check complete status of all modules.
	    	else if(app_get_gm_module_status_complete_play())
	    	{
	    		app_ss_display_stop_timer();
	    		app_set_mm_game_status(GAME_SCORESCREEN);

	    		//todo send complete status?
	    	}


	        break;

	    case GAME_SCORESCREEN:
	        // Display final score and wait for reset
	    	//todo temp button read
	    	btn1_state = button_get_state(&hbtn1);
	    	btn2_state = button_get_state(&hbtn2);
	    	btn3_state = button_get_state(&hbtn3);
	    	btn4_state = button_get_state(&hbtn4);


	    	if((btn1_state == BTN_SHORT_PRESS) ||
	    		(btn2_state == BTN_SHORT_PRESS) ||
				(btn3_state == BTN_SHORT_PRESS) ||
				(btn4_state == BTN_SHORT_PRESS))
	    	{
	    		app_set_gm_module_status_play(GAME_STATUS_IDLE);
	    		app_set_mm_game_status(GAME_IDLE);

	    		//set ss display to level select numbers
	    		app_ss_display_hide();

	    		//reset display buffer?
	    		app_ss_display_reset_mm_display_buffer();
	    		//todo temp fix to display a 0
	    		app_ss_display_set_numbers(0, 0);

	    		test_ss_num = 0;

	    		//TODO RESET ALL VALUES HERE
	    		/*
	    		 * current strikes //todo NEEDS TO BE IMPLEMENTED IN GAME STATUS, maybe an game_data_update_do function?
	    		 *
	    		 */
	    		app_reset_mm_level();
	    		app_reset_mm_timer();
	    		app_reset_mm_start_time();
	    		mm_reg_reset_max_strikes();
	    		app_mm_reset_ext_rgb_led();
	    		app_set_mm_ext_rgb_led_color(LED_BLACK);
	    		app_reset_mm_difficulty();
	    		app_reset_mm_module_status();
	    		app_mm_reset_subscribtions();

	    		memset(&game_data, 0, sizeof(game_data));

	    	}


	        break;

	    default:
	        // Fallback in case of an unexpected value
//	        current_state = GAME_IDLE;
	        break;
	}

}

/*
 * function that scans the game module slots every 1 second
 * updates the connected module register
 * updates the module ID registers
 * updates the module status registers
 * updates the module difficulty registers
 *
 *
 *
 * must be called before gameloop function in main()
 */
void app_update_data_do(void)
{
	if(timer_is_flag(T1S))
	{
		//enable 3V3 for all modules to see who's connected?

		//updates the connected module register
		app_mm_scan_modules();
		//updates the module status registers
		app_read_gm_module_status_all();
		//
		app_read_game_module_id_all();

//		app_set_mm_game_status(state)

		//todo temp make it so that it only updates if the game is active? and if that module is subscribed to the timer update
		//update timer to modules in play
		app_update_gm_timer_play();

		//update strikes to modules in play
		app_set_gm_strikes_play();
		//reset option for difficulty setting

		//if game is


	}
}


void app_set_mm_game_status(GAME_State_t state)
{
	uint8_t *app_data	= (uint8_t*)&main_module_data;

	Game_Data_TypeDef *pgame_data = &game_data;

	app_data[MM_GAME_STATUS_REG] = (app_data[MM_GAME_STATUS_REG] & MM_GAME_STATUS_STRIKE_MASK) | (state & MM_GAME_STATUS_STATUS_MASK);

	pgame_data->game_state = state;
}


void app_set_mm_level(uint16_t level)
{

	Game_Data_TypeDef *pgame_data = &game_data;

	// Copy selected level template into game_data
	pgame_data->level = levels[level];

	//store 16bit value in register
	MM_SET_U16(MM_LEVEL_LSB_REG, level);
}


uint16_t app_get_mm_level(void)
{
	//return 16 bit level register
	return MM_GET_U16(MM_LEVEL_LSB_REG);
}


void app_set_gm_level(uint8_t dev_addr)
{
	if (dev_addr < GAME_MODULE_1_DEV_ADDR || dev_addr > GAME_MODULE_11_DEV_ADDR)
	{
		return;
	}

	i2c_write(dev_addr, GM_LEVEL_LSB_REG, MM_LEVEL_LSB_REG, MM_LEVEL_SIZE);
}


void app_set_gm_level_play(void)
{
	Game_Data_TypeDef *pgame_data = &game_data;

	for (uint8_t i = 0; i < MAX_GAME_MODULES; i++)
	{
		if (pgame_data->level.game_module_ID[i] != 0)
		{
			app_set_gm_level(get_dev_addr_from_pos(i + 1));
		}
	}
}

void app_reset_mm_level(void)
{
        uint8_t *app_data = (uint8_t *)&main_module_data;
        //reset level register
        memset(&app_data[MM_LEVEL_REG], MM_LEVEL_DEFAULT, MM_LEVEL_SIZE);
}

void app_set_3v3_pwr_rail(uint8_t dev_address)
{
	//dev addr to pos
	uint8_t pos = get_pos_from_dev_addr(dev_address);

	switch(pos)
	{
		// power rail for game module 1 and 2 are always enabled (device enable)
	case 1:
	case 2:
		break;

		//enable 3V3 power rail for game module 3, 4 and 5
	case 3:
	case 4:
	case 5:
		HAL_GPIO_WritePin(EN_3V3_2_GPIO_Port, EN_3V3_2_Pin, SET);
		break;

		//enable 3V3 power rail for game module 6, 7 and 8
	case 6:
	case 7:
	case 8:
		HAL_GPIO_WritePin(EN_3V3_3_GPIO_Port, EN_3V3_3_Pin, SET);
		break;

		//enable 3V3 power rail for game module 9, 10 and 11
	case 9:
	case 10:
	case 11:
		HAL_GPIO_WritePin(EN_3V3_4_GPIO_Port, EN_3V3_4_Pin, SET);
		break;

	default:
		// Invalid dev_address (pos == 0)
		return;
	}

	uint16_t enable_mask = (uint16_t)0x01 << (pos - 1);

	//get current 3v3 power mask from the register
	uint16_t pow_3v3_mask = MM_GET_U16(MM_POWER_3V3_REG);

	//enable
	pow_3v3_mask |= enable_mask;

	//store active power rail mask in register
	MM_SET_U16(MM_POWER_3V3_REG, pow_3v3_mask);
}

void app_reset_3v3_pwr_rail(uint8_t dev_address)
{
    // dev addr to pos (1..11, or 0 if invalid)
    uint8_t pos = get_pos_from_dev_addr(dev_address);

    if (pos == 0)
    {
        return;
    }

    uint16_t disable_mask = (uint16_t)0x01 << (pos - 1);

    // get current 3v3 power mask from the register and clear this module's bit
    uint16_t pow_3v3_mask = MM_GET_U16(MM_POWER_3V3_REG);
    pow_3v3_mask &= ~disable_mask;

    // store updated power rail mask in register
    MM_SET_U16(MM_POWER_3V3_REG, pow_3v3_mask);

    // Only turn off the physical GPIO rail if all modules sharing that rail are now disabled
    switch (pos)
    {
        // power rail for game module 1 and 2 are always enabled (device enable)
        case 1:
        case 2:
            break;

        // disable 3V3 power rail if modules 3, 4, and 5 (bits 2, 3, 4 -> 0x001C) are all off
        case 3:
        case 4:
        case 5:
            if ((pow_3v3_mask & MM_POWER_3V3_RAIL_3_4_5_MASK) == 0)
            {
                HAL_GPIO_WritePin(EN_3V3_2_GPIO_Port, EN_3V3_2_Pin, RESET);
            }
            break;

        // disable 3V3 power rail if modules 6, 7, and 8 (bits 5, 6, 7 -> 0x00E0) are all off
        case 6:
        case 7:
        case 8:
            if ((pow_3v3_mask & MM_POWER_3V3_RAIL_6_7_8_MASK) == 0)
            {
                HAL_GPIO_WritePin(EN_3V3_3_GPIO_Port, EN_3V3_3_Pin, RESET);
            }
            break;

        // disable 3V3 power rail if modules 9, 10, and 11 (bits 8, 9, 10 -> 0x0700) are all off
        case 9:
        case 10:
        case 11:
            if ((pow_3v3_mask & MM_POWER_3V3_RAIL_9_10_11_MASK) == 0)
            {
                HAL_GPIO_WritePin(EN_3V3_4_GPIO_Port, EN_3V3_4_Pin, RESET);
            }
            break;

        default:
            break;
    }
}

//TODO add a check that the 3V3 power rail is on, 5V may not be enabled if 3V3 is disabled
void app_set_5v_pwr_rail(uint8_t dev_address)
{
	//dev addr to pos
	uint8_t pos = get_pos_from_dev_addr(dev_address);

	switch(pos)
	{
		//enable 5V power rail for game module 1 and 2
	case 1:
	case 2:
		HAL_GPIO_WritePin(EN_5V_1_GPIO_Port, EN_5V_1_Pin, SET);
		break;

		//enable 5V power rail for game module 3, 4 and 5
	case 3:
	case 4:
	case 5:
		HAL_GPIO_WritePin(EN_5V_2_GPIO_Port, EN_5V_2_Pin, SET);
		break;

		//enable 5V power rail for game module 6, 7 and 8
	case 6:
	case 7:
	case 8:
		HAL_GPIO_WritePin(EN_5V_3_GPIO_Port, EN_5V_3_Pin, SET);
		break;

		//enable 5V power rail for game module 9, 10 and 11
	case 9:
	case 10:
	case 11:
		HAL_GPIO_WritePin(EN_5V_4_GPIO_Port, EN_5V_4_Pin, SET);
		break;
	}

	uint16_t enable_mask = (uint16_t)0x01 << (pos - 1);

	//get current 5v power mask from the register
	uint16_t pow_5v_mask = MM_GET_U16(MM_POWER_5V_REG);

	//enable
	pow_5v_mask |= enable_mask;

	//store active power rail mask in register
	MM_SET_U16(MM_POWER_5V_REG, pow_5v_mask);
}

void app_reset_5v_pwr_rail(uint8_t dev_address)
{
    uint8_t pos = get_pos_from_dev_addr(dev_address);

    if (pos == 0)
    {
        return;
    }

    uint16_t disable_mask = (uint16_t)0x01 << (pos - 1);

    // get current 5v power mask from the register and clear this module's bit
    uint16_t pow_5v_mask = MM_GET_U16(MM_POWER_5V_REG);
    pow_5v_mask &= ~disable_mask;

    // store updated power rail mask in register
    MM_SET_U16(MM_POWER_5V_REG, pow_5v_mask);

    // Only turn off the physical GPIO rail if all modules sharing that rail are now disabled
    switch (pos)
    {
        // power rail for game module 1 and 2 are always enabled (device enable)
        case 1:
        case 2:
        	if ((pow_5v_mask & MM_POWER_5V_RAIL_1_2_MASK) == 0)
			{
        		HAL_GPIO_WritePin(EN_5V_1_GPIO_Port, EN_5V_1_Pin, RESET);
			}
            break;

        // disable 5V power rail if modules 3, 4, and 5 (bits 2, 3, 4 -> 0x001C) are all off
        case 3:
        case 4:
        case 5:
            if ((pow_5v_mask & MM_POWER_5V_RAIL_3_4_5_MASK) == 0)
            {
                HAL_GPIO_WritePin(EN_5V_2_GPIO_Port, EN_5V_2_Pin, RESET);
            }
            break;

        // disable 5V power rail if modules 6, 7, and 8 (bits 5, 6, 7 -> 0x00E0) are all off
        case 6:
        case 7:
        case 8:
            if ((pow_5v_mask & MM_POWER_5V_RAIL_6_7_8_MASK) == 0)
            {
                HAL_GPIO_WritePin(EN_5V_3_GPIO_Port, EN_5V_3_Pin, RESET);
            }
            break;

        // disable 5V power rail if modules 9, 10, and 11 (bits 8, 9, 10 -> 0x0700) are all off
        case 9:
        case 10:
        case 11:
            if ((pow_5v_mask & MM_POWER_5V_RAIL_9_10_11_MASK) == 0)
            {
                HAL_GPIO_WritePin(EN_5V_4_GPIO_Port, EN_5V_4_Pin, RESET);
            }
            break;

        default:
            break;
    }
}


//TODO blocking function
//reads module ID from game module
void app_read_game_module_id(uint8_t dev_address)
{
    // calculate module position based on dev addr
    uint8_t module_pos = (dev_address - GAME_MODULE_1_DEV_ADDR) + 1;
    uint8_t error;

    if (module_pos < 1 || module_pos > 11)
    {
        return;
    }

    uint8_t reg_offset = MM_GAME_MOD_1_ID_LSB_REG + ((module_pos - 1) * 2);


    error = i2c_read(dev_address, GM_GAME_ID_REG, reg_offset, GM_GAME_ID_SIZE);

    //if no module is found, reset register
    if(error != SUCCESS)
    {
    	uint8_t *app_data	= (uint8_t*)&main_module_data;

    	//TODO reset to default value
    	app_data[reg_offset] = 0;

    }
}

//TODO blocking function
//reads module ID from all game module
void app_read_game_module_id_all(void)
{
	//get connected modules
	uint16_t connected_modules = app_get_conn_modules_mask();

	for(uint8_t i = 0; i < MAX_GAME_MODULES; i++)
	{
		// read connected modules
		if((connected_modules >> i) & 0x01)
		{
			uint8_t dev_addr = get_dev_addr_from_pos(i + 1);

			app_read_game_module_id(dev_addr);
		}
		//if its not connected set its register to default value
		else
		{
			uint8_t *app_data	= (uint8_t*)&main_module_data;

			//TODO set to default value (update 0 to be defined default value)
			app_data[MM_GAME_MOD_1_ID_LSB_REG + (i * 2)] = 0;
			app_data[MM_GAME_MOD_1_ID_MSB_REG + (i * 2)] = 0;
		}
	}
}

uint16_t app_get_game_module_id(uint8_t dev_address)
{
	uint8_t reg_offset = get_module_id_reg_offset(dev_address);

	if (reg_offset == 0)
	{
		return 0; // TODO: errorhandler
	}

	uint8_t *app_data = (uint8_t *)&main_module_data;

	uint8_t mod_id_lsb = app_data[reg_offset];
	uint8_t mod_id_msb = app_data[reg_offset + 1];

	uint16_t mod_id = ((uint16_t)mod_id_msb << 8) | mod_id_lsb;

	return mod_id;
}

//blocking function
void app_set_gm_module_status(GAME_STATUS_t status, uint8_t module_pos)
{
	uint8_t *app_data	= (uint8_t*)&main_module_data;

	uint8_t dev_addr;
	uint8_t status_reg;

	//get device address, tied to its physical position.
	dev_addr = get_dev_addr_from_pos(module_pos);
	//get status register of the module to update
	status_reg = MM_MODULE_1_STATUS_REG + (module_pos - 1);

	//update status byte
	app_data[status_reg] = ((app_data[status_reg] & MM_MODULE_STATUS_STRIKE_MASK) | (status & MM_MODULE_STATUS_STATUS_MASK));

	//transmit updated status byte
	i2c_write(dev_addr, GM_MODULE_STATUS_REG, status_reg, GM_MODULE_STATUS_SIZE);

}


void app_set_gm_module_status_play(GAME_STATUS_t status)
{
	Game_Data_TypeDef *pgame_data = &game_data;

	for(uint8_t i = 0; i < MAX_GAME_MODULES; i++)
	{
		if(pgame_data->level.game_module_ID[i] != 0)
		{
			app_set_gm_module_status(status, i + 1);
		}
	}
}


//TODO its currently a blocking function, make it IT
//TODO change that it sets connected modules to start (start the required GM only?)
void app_set_gm_module_status_all(GAME_STATUS_t status)
{
	uint8_t *app_data	= (uint8_t*)&main_module_data;

	//stitch together connected modules data
	uint16_t connected_modules = (uint16_t)app_data[MM_CONN_MOD_LSB_REG] | ((uint16_t)app_data[MM_CONN_MOD_MSB_REG] << 8);
	uint8_t dev_addr;
	uint8_t status_reg;

	for(uint8_t i = 0; i < MAX_GAME_MODULES; i++)
	{
		if((connected_modules >> i) & 0x01)
		{
			dev_addr = get_dev_addr_from_pos(i+1);

			//update status byte reg with status byte
			app_data[MM_MODULE_1_STATUS_REG + i] = status;

			//get status register of the module to update
			status_reg = MM_MODULE_1_STATUS_REG + i;

			//transmit updated status byte
			i2c_write(dev_addr, GM_MODULE_STATUS_REG, status_reg, GM_MODULE_STATUS_SIZE);
		}
	}
}

void app_read_gm_module_status(uint8_t module_pos)
{
	uint8_t *app_data	= (uint8_t*)&main_module_data;
	uint8_t dev_addr;
	uint8_t status_reg;
	uint8_t error;

	//get device address, tied to its physical position.
	dev_addr = get_dev_addr_from_pos(module_pos);

	//get status register of the module to read from
	status_reg = MM_MODULE_1_STATUS_REG + (module_pos - 1);

	error = i2c_read(dev_addr, GM_MODULE_STATUS_REG, status_reg, MM_MODULE_STATUS_SIZE);

	//error during reading the module
	if(error != SUCCESS)
	{
		//TODO set default values in register
		//set register to its default value
		app_data[status_reg] = GAME_STATUS_IDLE;
	}
}

void app_read_gm_module_status_all(void)
{
	uint8_t *app_data	= (uint8_t*)&main_module_data;

	uint16_t conn_mod_mask = app_get_conn_modules_mask();

	// loop thgouh all connected modules to get theiur status
	for(uint8_t i = 0; i < MAX_GAME_MODULES; i++)
	{
		//if a connected module is present, scan for status
		if((conn_mod_mask >> i) & 0x01)
		{
			app_read_gm_module_status(i+1);
		}
		else
		{
			//TODO change 0 to a default value define
			//TODO move the reset to a seperate function
			app_data[MM_MODULE_1_STATUS_REG + i] = 0;
		}
	}

}

uint8_t app_get_gm_module_status(uint8_t module_pos)
{
	uint8_t *app_data	= (uint8_t*)&main_module_data;

	uint8_t reg = MM_MODULE_1_STATUS_REG + (module_pos - 1);

	return app_data[reg] & MM_MODULE_STATUS_STATUS_MASK;
}


// returns 1 if all modules in play have completed status, otherwise 0
uint8_t app_get_gm_module_status_complete_play(void)
{
	Game_Data_TypeDef *pgame_data = &game_data;

	for (uint8_t i = 0; i < MAX_GAME_MODULES; i++)
	{
		if (pgame_data->level.game_module_ID[i] != 0)
		{
			uint8_t status = app_get_gm_module_status(i + 1);

			if (status != MM_MODULE_STATUS_STATUS_COMPLETED)
			{
				return 0U;
			}
		}
	}

	return 1U;
}


void app_reset_mm_module_status(void)
{
	uint8_t *app_data	= (uint8_t*)&main_module_data;

	//reset module status register of all modules to its default value
	memset(&app_data[MM_MODULE_1_STATUS_REG], MM_MODULE_STATUS_DEFAULT, MM_MODULE_STATUS_SIZE * MAX_GAME_MODULES);
}


//blocking function
void app_set_gm_difficulty(uint16_t difficulty ,uint8_t module_pos)
{
	Data_Structure_MainModule_TypeDef *app_data	= &main_module_data;

	uint8_t dev_addr;
	uint8_t status_reg;
	uint8_t difficulty_lsb;
	uint8_t difficulty_msb;

	//TODO add difficulty and module position guard with error handling

	//split the difficulty into lsb and msb.
	difficulty_lsb = (uint8_t)difficulty & 0xFF;
	difficulty_msb = (uint8_t)(difficulty >> 8);

	//get device address, tied to its physical position.
	dev_addr = get_dev_addr_from_pos(module_pos);

	//store new difficulty into the registers
	((uint8_t *)app_data)[MM_GAME_MOD_1_DIFF_LSB_REG + ((module_pos - 1)* MM_GAME_MOD_DIFF_SIZE)] = difficulty_lsb;
	((uint8_t *)app_data)[MM_GAME_MOD_1_DIFF_MSB_REG + ((module_pos - 1)* MM_GAME_MOD_DIFF_SIZE)] = difficulty_msb;

	//get status register of the module to update
	status_reg = MM_GAME_MOD_1_DIFF_LSB_REG + (((module_pos - 1) * MM_GAME_MOD_DIFF_SIZE));

	//send new game module difficulty
	i2c_write(dev_addr, GM_GAME_MOD_DIFF_LSB_REG, status_reg, GM_GAME_MOD_DIFF_SIZE);
}

/*!**********************************************************************************
 * @fn      void app_set_gm_difficulty_play(void)
 *
 * @brief   Iterates through all game module slots and sends the configured level
 *          difficulty to each active module selected for the current level.
 *
 * @return  None.
 ************************************************************************************/
void app_set_gm_difficulty_play(void)
{
	Game_Data_TypeDef *pgame_data = &game_data;

	// Loop through all game module slots (0 to MAX_GAME_MODULES - 1)
	for (uint8_t i = 0; i < MAX_GAME_MODULES; i++)
	{
		// Only send difficulty to slots that have an active module mapped for this level
		if (pgame_data->level.game_module_ID[i] != 0)
		{
			app_set_gm_difficulty(pgame_data->level.game_module_difficulty[i], i + 1);
		}
	}
}

void app_reset_mm_difficulty(void)
{
	uint8_t *app_data = (uint8_t *)&main_module_data;

	//reset difficulty registers for all modules
	memset(&app_data[MM_GAME_MOD_1_DIFF_LSB_REG], MM_GAME_MOD_DIFF_DEFAULT, MM_GAME_MOD_DIFF_SIZE * MAX_GAME_MODULES);
}

void app_set_mm_start_time(void)
{
	uint8_t *app_data = (uint8_t *)&main_module_data;
	Game_Data_TypeDef *pgame_data = &game_data;

	uint8_t minutes = pgame_data->level.start_time[0];
	uint8_t seconds = pgame_data->level.start_time[1];

	// Guard seconds so it stays within 0..59
	if (seconds > 59)
	{
		seconds = 59;
	}

	// Set start time in Main Module registers
	app_data[MM_START_TIME_M_REG] = minutes;
	app_data[MM_START_TIME_S_REG] = seconds;

	// Set start time in the seven-segment time display registers
	app_data[MM_SS_TIME_M_REG]      = minutes;
	app_data[MM_SS_TIME_S_REG]      = seconds << 2;
	app_data[MM_SS_TIME_MS_LSB_REG] = 0;
}


void app_set_gm_start_time(uint8_t dev_addr)
{
	//guard for invalid dev_addr
	if (dev_addr < GAME_MODULE_1_DEV_ADDR || dev_addr > GAME_MODULE_11_DEV_ADDR)
	{
	    return; //TODO add errorhandler
	}

	i2c_write(dev_addr, GM_START_TIME_REG, MM_START_TIME_REG, MM_START_TIME_SIZE);

}


void app_set_gm_start_time_play(void)
{
	Game_Data_TypeDef *pgame_data = &game_data;

	for (uint8_t i = 0; i < MAX_GAME_MODULES; i++)
	{
		if (pgame_data->level.game_module_ID[i] != 0)
		{
			app_set_gm_start_time(get_dev_addr_from_pos(i + 1));
		}
	}
}

void app_reset_mm_start_time(void)
{
	uint8_t *app_data = (uint8_t *)&main_module_data;

	//reset start time register
	memset(&app_data[MM_START_TIME_REG], MM_START_TIME_DEFAULT, MM_START_TIME_SIZE);
}

void app_update_gm_timer(uint8_t dev_addr)
{
	if (dev_addr < GAME_MODULE_1_DEV_ADDR || dev_addr > GAME_MODULE_11_DEV_ADDR)
	{
		return;	//todo add errorhandler
	}

	i2c_write(dev_addr, GM_SS_TIME_REG, MM_SS_TIME_REG, MM_SS_TIME_SIZE);
}

void app_update_gm_timer_play(void)
{
	Game_Data_TypeDef *pgame_data = &game_data;

	for (uint8_t i = 0; i < MAX_GAME_MODULES; i++)
	{
		if (pgame_data->level.game_module_ID[i] != 0)
		{
			uint8_t dev_addr = get_dev_addr_from_pos(i + 1);
			app_update_gm_timer(dev_addr);
		}
	}
}

void app_reset_mm_timer(void)
{
	uint8_t *app_data = (uint8_t *)&main_module_data;

	//reset timer register
	memset(&app_data[MM_SS_TIME_REG], MM_SS_TIME_DEFAULT, MM_SS_TIME_SIZE);
}


//gets current strikes from a module register
uint8_t app_get_gm_strike(uint8_t module_pos)
{
	uint8_t *app_data = (uint8_t *)&main_module_data;

	if(module_pos > MAX_GAME_MODULES)
		return 0; //todo return errorcode

	//extract strikes from the module status registers
	uint8_t strikes = (app_data[MM_MODULE_1_STATUS_REG + (module_pos-1)] & MM_MODULE_STATUS_STRIKE_MASK) >> 4;

	return strikes;
}

// gets combined strikes from all modules currently in play
uint8_t app_get_gm_strike_play(void)
{
	uint8_t *app_data = (uint8_t *)&main_module_data;
	Game_Data_TypeDef *pgame_data = &game_data;
	uint8_t strikes = 0;

	// loop through all module slots and sum strikes only for active modules
	for (uint8_t i = 0; i < MAX_GAME_MODULES; i++)
	{
		if (pgame_data->level.game_module_ID[i] != 0)
		{
			strikes += app_get_gm_strike(i + 1);
		}
	}

	//shift left by 4 to line up with the strike mask
	uint8_t reg_strikes = strikes << 4;
	//update strikes in register
	app_data[MM_GAME_STATUS_REG] = (reg_strikes & MM_GAME_STATUS_STRIKE_MASK) | (app_data[MM_GAME_STATUS_REG] & MM_GAME_STATUS_STATUS_MASK);

	// return combined strikes
	return strikes;
}


//void app_set_mm_max_strikes(void)
//{
//	uint8_t *app_data = (uint8_t *)&main_module_data;
//	Game_Data_TypeDef *pgame_data = &game_data;
//
//	app_data[MM_MAX_STRIKES_REG] = pgame_data->level.max_strikes;
//}


//uint8_t app_get_mm_max_strikes(void)
//{
//	uint8_t *app_data = (uint8_t *)&main_module_data;
//
//	return app_data[MM_MAX_STRIKES_REG];
//}

//set max strikes to selected physical position game modules
void app_set_gm_max_strikes(uint8_t pos)
{

	//todo add position guard

	uint8_t dev_addr = get_dev_addr_from_pos(pos);

	i2c_write(dev_addr, GM_MAX_STRIKES_REG, MM_MAX_STRIKES_REG, MM_MAX_STRIKES_SIZE);
}

//set max strikes to all game modules in play
void app_set_gm_max_strikes_play(void)
{
	Game_Data_TypeDef *pgame_data = &game_data;

	for (uint8_t i = 0; i < MAX_GAME_MODULES; i++)
	{
		if (pgame_data->level.game_module_ID[i] != 0)
		{
			app_set_gm_max_strikes(i + 1);
		}
	}
}

//set current strikes to selected physical position game modules
void app_set_gm_strikes(uint8_t pos)
{

	//todo add position guard

	uint8_t dev_addr = get_dev_addr_from_pos(pos);

	i2c_write(dev_addr, GM_GAME_STATUS_REG, MM_GAME_STATUS_REG, GM_GAME_STATUS_SIZE);
}

//set current strikes to all game modules in play
void app_set_gm_strikes_play(void)
{
	Game_Data_TypeDef *pgame_data = &game_data;

	for (uint8_t i = 0; i < MAX_GAME_MODULES; i++)
	{
		if (pgame_data->level.game_module_ID[i] != 0)
		{
			app_set_gm_strikes(i + 1);
		}
	}
}

//void app_mm_reset_max_strikes(void)
//{
//        uint8_t *app_data = (uint8_t *)&main_module_data;
//        //reset max strikes register.
//        memset(&app_data[MM_MAX_STRIKES_REG], MM_MAX_STRIKES_DEFAULT, MM_MAX_STRIKES_SIZE);
//}


void app_mm_reset_subscribtions(void)
{
	uint8_t *app_data = (uint8_t *)&main_module_data;

	//reset subscribtion registers to its default value
	memset(&app_data[MM_GAME_MOD_1_SUB_REG], MM_GAME_MOD_SUB_DEFAULT, MM_GAME_MOD_SUB_SIZE * MAX_GAME_MODULES);
}

//??
static uint8_t get_module_id_reg_offset(uint8_t dev_address)
{
    if (dev_address < GAME_MODULE_1_DEV_ADDR || dev_address > GAME_MODULE_11_DEV_ADDR)
    {
        return 0; // Invalid address
    }

    return MM_GAME_MOD_1_ID_LSB_REG + ((dev_address - GAME_MODULE_1_DEV_ADDR) * 2);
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


/*!**********************************************************************************
 * @fn      bool map_level_modules(Level_TypeDef *active_level,
 *                                 uint8_t connected_modules[MAX_GAME_MODULES],
 *                                 uint16_t missing_modules[MAX_GAME_MODULES],
 *                                 uint8_t *missing_count)
 *
 * @brief   Validates that all modules required by the selected level are connected,
 *          randomly assigns physical slots when duplicate modules are present, and
 *          reorders the active level's module ID and difficulty arrays to match.
 *
 * @param[in,out] active_level       Pointer to a writable (RAM) copy of the selected Level_TypeDef.
 *                                   On return, game_module_ID and game_module_difficulty are
 *                                   reordered to match physical slot indices (0 to MAX_GAME_MODULES - 1).
 * @param[in]     connected_modules  Array of connected module IDs indexed by physical slot.
 * @param[out]    missing_modules    array populated with the IDs of any required modules
 *                                   that were not found.
 * @param[out]    missing_count      pointer updated with the total number of missing
 *                                   modules.
 *
 * @note    Checks all required modules even if one is missing so that partially matched
 *          modules remain mapped in active_level and all missing module IDs are reported.
 *
 * @return  false if all required modules are connected and mapped; true if one or more are missing.
 ************************************************************************************/
bool map_level_modules(Level_TypeDef *active_level,
                           uint8_t connected_modules[MAX_GAME_MODULES],
                           uint16_t missing_modules[MAX_GAME_MODULES],
                           uint8_t *missing_count)
{
    uint16_t reordered_ids[MAX_GAME_MODULES] = {0};
    uint16_t reordered_diff[MAX_GAME_MODULES] = {0};
    bool slot_claimed[MAX_GAME_MODULES] = {false};
    uint8_t miss_idx = 0;

   // loop through all modules required by the selected level (amount of modules, stored in active_level->game_module_count)
    for (uint8_t req_idx = 0; req_idx < active_level->game_module_count; req_idx++)
    {
        uint16_t target_id = active_level->game_module_ID[req_idx];
        uint8_t matching_slots[MAX_GAME_MODULES];
        uint8_t match_count = 0;

        // Loop through all physical slots (0-10) to see if a connected module (unclaimed) matches the required module ID.
        for (uint8_t slot = 0; slot < MAX_GAME_MODULES; slot++)
        {
            uint16_t connected_id = (uint16_t)connected_modules[slot];

            if (!slot_claimed[slot] && (connected_id != 0) && (connected_id == target_id))
            {
                matching_slots[match_count++] = slot;
            }
        }

        // store missing modules in the missing_modules array
        if (match_count == 0)
        {
            if (missing_modules != NULL)
            {
                missing_modules[miss_idx] = target_id;
            }
            miss_idx++;
            continue;
        }

        // Pick a random module (in case of duplicate modules plugged in, otherwise take the first match)
        uint8_t chosen_idx = (match_count > 1) ? (uint8_t)get_random_number(0, match_count - 1) : 0;
        uint8_t chosen_slot = matching_slots[chosen_idx];

        // Assign module ID and difficulty to that physical slot and mark it claimed
        reordered_ids[chosen_slot]  = target_id;
        reordered_diff[chosen_slot] = active_level->game_module_difficulty[req_idx];
        slot_claimed[chosen_slot]   = true;
    }

    // store the mapped positions so the caller knows which slots are already valid
    memcpy(active_level->game_module_ID, reordered_ids, sizeof(reordered_ids));
    memcpy(active_level->game_module_difficulty, reordered_diff, sizeof(reordered_diff));

    // update missing module counter
    if (missing_count != NULL)
    {
        *missing_count = miss_idx;
    }

    return (miss_idx != 0);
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
