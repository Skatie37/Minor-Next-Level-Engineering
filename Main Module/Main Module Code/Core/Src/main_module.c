/*
 * main_module.c
 *
 *  Created on: 19 sep 2026
 *      Author: A_Wil
 */



#include "string.h"
#include "stdlib.h"
#include <stdbool.h>
#include <general_settings.h>
#include <main_module.h>
#include <i2c_master.h>
#include <app_led.h>
#include <timer.h>
#include <app_ss_display.h>

//temp
#include <button.h>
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
 * - module count
 * - module ID [MAX_GAME_MODULES]
 * - module difficulty [MAX_GAME_MODULES]
 * - external led count
 * - external led difficulty
 */

Level_TypeDef levels[5] =
{
    {{10,0}, 1, {MODULE_ID_BUTTON}, {1,1}, 1, 1}, // Level 1
    {{10,0}, 2, {MODULE_ID_BUTTON, MODULE_ID_MAZE},	{1,1}, 1, 1}, // Level 2
    {{10,0}, 3, {MODULE_ID_BUTTON, MODULE_ID_BUTTON, MODULE_ID_MAZE},	{1,1}, 1, 1}, // Level 3
    {{10,0}, 4, {MODULE_ID_BUTTON},	{1,1}, 1, 1}, // Level 4
    {{10,0}, 5, {MODULE_ID_BUTTON},	{1,1}, 1, 1} // Level 5
};


/*****************************************
 * LOCAL FUNCTION DEFINES
 ****************************************/
uint8_t get_dev_addr_from_pos(uint8_t position);
uint8_t get_pos_from_dev_addr(uint8_t dev_addr);
//bool mm_get_drdy(uint8_t DevAddress);
static uint8_t get_module_id_reg_offset(uint8_t dev_address);
bool map_level_modules(Level_TypeDef *active_level, uint8_t connected_modules[MAX_GAME_MODULES], uint16_t missing_modules[MAX_GAME_MODULES], uint8_t *missing_count);
void rng_seed(void);
uint32_t get_random_number(uint32_t min, uint32_t max);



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

	//get rng seed
	rng_seed();

	app_set_3v3_pwr_rail(get_dev_addr_from_pos(1));
	app_set_3v3_pwr_rail(get_dev_addr_from_pos(2));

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

	uint8_t connected_modules_mask_lsb = app_data[MM_CONN_MOD_LSB_REG];
	uint8_t connected_modules_mask_msb = app_data[MM_CONN_MOD_MSB_REG] & MM_CONN_MOD_MSB_MASK;

	uint16_t connected_modules = (uint16_t)(connected_modules_mask_msb << 8) | connected_modules_mask_lsb;

	return connected_modules;
}

/********************************
 * GAME LOOP
 *******************************/
void app_game_loop_do(void)
{
	Game_Data_TypeDef *pgame_data = &game_data;
	Level_TypeDef *plevel = levels;

	GAME_State_t current_state = pgame_data->game_state;

	switch (current_state)
	{
	    case GAME_IDLE:

	    	BTN_State_t btn4_state = button_get_state(&hbtn4);

	    	if(btn4_state == BTN_SHORT_PRESS)
	    	{
	    		//generate random seed
	    		rng_seed();

	    		//TODO this is a placeholder levelselect
	    		pgame_data->level = &plevel[2];

	    		pgame_data->game_state = GAME_INIT_LEVEL_SETUP;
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

			/*
			 * TODO this is where we randomize the external led based on the info in the struct
			 *
			 */


	    	//TODO tidy this up
	    	//enable all 3v3 power rails (to power the microcontroller)
	    	app_set_3v3_pwr_rail(GAME_MODULE_1_DEV_ADDR);
	    	app_set_3v3_pwr_rail(GAME_MODULE_2_DEV_ADDR);
	    	app_set_3v3_pwr_rail(GAME_MODULE_3_DEV_ADDR);
	    	app_set_3v3_pwr_rail(GAME_MODULE_4_DEV_ADDR);
	    	app_set_3v3_pwr_rail(GAME_MODULE_5_DEV_ADDR);
	    	HAL_Delay(100);

	    	uint8_t time_m = pgame_data->level->start_time[0];
	    	uint8_t time_s = pgame_data->level->start_time[1];

	    	app_ss_display_set_start_time(time_m, time_s);
	    	app_ss_display_show();

	    	// set GM ID's in gamedata struct
	    	// set GM count in gamedata struct


	    	pgame_data->game_state = GAME_INIT_DISCOVERY;

	        break;

	    case GAME_INIT_DISCOVERY:

	    	app_mm_scan_modules();
	    	uint16_t conn_mod_mask = app_get_conn_modules_mask();

	    	app_set_game_status_all(GAME_START);
	    	//loop through all module slots
	    	for(uint8_t i = 0; i < MAX_GAME_MODULES; i++)
	    	{
	    		//if a module is connected
	    		if((conn_mod_mask >> i) & 0x01)
	    		{
	    			Game_Data_TypeDef *pgame_data = &game_data;

	    			//read the connected game module ID
	    			app_read_game_module_id(get_dev_addr_from_pos(i+1));
	    			uint16_t mod_id = app_get_game_module_id(get_dev_addr_from_pos(i+1));

	    			//store mod_id in game struct at the position it is connected in
	    			pgame_data->connected_modules[i] = mod_id;
	    		}
	    	}

	    	//check if the modules specified in pgame_data->level->game_module_ID are present
	    	// check this in pgame_data->connected_modules one by one


	    	for(uint8_t i = 0; i < MAX_GAME_MODULES; i++)
	    	{

	    	}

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
	    	uint8_t missing_count;

	    	uint8_t error = map_level_modules(pgame_data->level, pgame_data->connected_modules, missing_modules, &missing_count);



	    	uint32_t random_num = get_random_number(1, 5);



	    	//scan connected modules
	    	//scan what module ID's all connected modules have
	    	// store module ID's in connected_modules[MAX_GAME_MODULES];

	    	//TODO temp 5v enable
	    	app_set_5v_pwr_rail(GAME_MODULE_1_DEV_ADDR);
	    	app_set_5v_pwr_rail(GAME_MODULE_2_DEV_ADDR);
	    	app_set_5v_pwr_rail(GAME_MODULE_3_DEV_ADDR);
	    	app_set_5v_pwr_rail(GAME_MODULE_4_DEV_ADDR);
	    	app_set_5v_pwr_rail(GAME_MODULE_5_DEV_ADDR);

	    	pgame_data->game_state = GAME_INIT_CONFIGURE;
	        break;

	    case GAME_INIT_CONFIGURE:
	        // Configure connected modules for the selected level
	        break;

	    case GAME_LOOP:
	        // Main active gameplay logic
	        break;

	    case GAME_SCORESCREEN:
	        // Display final score and wait for reset
	        break;

	    default:
	        // Fallback in case of an unexpected value
	        current_state = GAME_IDLE;
	        break;
	}

}

//TODO store it in a register?
void app_set_game_loop_state(GAME_State_t state)
{
	Game_Data_TypeDef *pgame_data = &game_data;

	pgame_data->game_state = state;
}


void app_set_level(uint16_t level)
{

}

uint16_t app_get_level(void)
{
	return 0;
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
void app_read_game_module_id(uint8_t dev_address)
{
    // calculate module position based on dev addr
    uint8_t module_pos = (dev_address - GAME_MODULE_1_DEV_ADDR) + 1;

    if (module_pos < 1 || module_pos > 11)
    {
        return;
    }

    uint8_t reg_offset = MM_GAME_MOD_1_ID_LSB_REG + ((module_pos - 1) * 2);

    i2c_read(dev_address, GM_GAME_ID_REG, reg_offset, GM_GAME_ID_SIZE);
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


void app_set_game_status(GAME_STATUS_t status, uint8_t module_pos)
{
	uint8_t *app_data	= (uint8_t*)&main_module_data;

	uint8_t dev_addr;
	uint8_t status_reg;

	//get device address, tied to its physical position.
	dev_addr = get_dev_addr_from_pos(module_pos);
	//get status register of the module to update
	status_reg = MM_GAME_MOD_1_STATUS_REG + (module_pos - 1);

	//update status byte
	app_data[status_reg] = status;

	//transmit updated status byte
	i2c_write_IT(dev_addr, GM_GAME_STATUS_REG, status_reg, GM_GAME_STATUS_SIZE);

}

//TODO its currently a blocking function, make it IT
//TODO change that it sets connected modules to start (start the required GM only?)
void app_set_game_status_all(GAME_STATUS_t status)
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
			app_data[MM_GAME_MOD_1_STATUS_REG + i] = status;

			//get status register of the module to update
			status_reg = MM_GAME_MOD_1_STATUS_REG + i;

			//transmit updated status byte
			i2c_write(dev_addr, GM_GAME_STATUS_REG, status_reg, GM_GAME_STATUS_SIZE);
		}
	}
}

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
	((uint8_t *)app_data)[MM_GAME_MOD_1_DIFF_LSB_REG + ((module_pos - 1)* MM_GAME_MOD_1_DIFF_SIZE)] = difficulty_lsb;
	((uint8_t *)app_data)[MM_GAME_MOD_1_DIFF_MSB_REG + ((module_pos - 1)* MM_GAME_MOD_1_DIFF_SIZE)] = difficulty_msb;

	//get status register of the module to update
	status_reg = MM_GAME_MOD_1_DIFF_LSB_REG + (((module_pos - 1) * MM_GAME_MOD_1_DIFF_SIZE));

	//send new game module difficulty
	i2c_write_IT(dev_addr, GM_GAME_MOD_DIFF_LSB_REG, status_reg, GM_GAME_MOD_DIFF_SIZE);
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
 * @return  true if all required modules are connected and mapped; false if one or more are missing.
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

    return (miss_idx == 0);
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
