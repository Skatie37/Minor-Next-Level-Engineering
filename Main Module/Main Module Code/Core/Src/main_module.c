/*
 * main_module.c
 *
 *  Created on: 19 sep 2026
 *      Author: A_Wil
 */



#include "string.h"
#include <general_settings.h>
#include <main_module.h>
#include <i2c_master.h>
#include <app_led.h>

extern uint8_t RxTxBufferHeader[MAX_QUEUE_SIZE][HEADER_FRAME_SIZE];
extern uint8_t RxTxBuffer[MAX_QUEUE_SIZE][MAX_BUFFER_SIZE];
extern uint8_t QueCounter;
extern bool NewDataFlag;

uint8_t comm_process_counter = 0;

Data_Structure_MainModule_TypeDef main_module_data = {0};
Header_Frame_TypeDef header_frame = {0};
Game_Data_TypeDef game_data = {0};

extern I2C_HandleTypeDef hi2c1;


/*****************************************
 * LOCAL FUNCTION DEFINES
 ****************************************/
uint8_t get_dev_addr_from_pos(uint8_t position);
//bool mm_get_drdy(uint8_t DevAddress);



void app_mm_init(void)
{
	Data_Structure_MainModule_TypeDef *pdata		= &main_module_data;
	Game_Data_TypeDef *pgame_data		= &game_data;

	//TODO temp dev addr
	pdata->DEV_ADDR 					= MODULE_DEV_ADDR;

	pdata->DUMMY_ADDR_1 				= 0x11;
	pdata->DUMMY_ADDR_2					= 0x22;
	pdata->DUMMY_ADDR_3 				= 0x33;
	pdata->DUMMY_ADDR_4 				= 0x44;
	pdata->DUMMY_ADDR_5					= 0x55;
	pdata->DUMMY_ADDR_6 				= 0x66;

	pgame_data->module_dev_address[1] = GAME_MODULE_1_DEV_ADDR;
	pgame_data->module_dev_address[2] = GAME_MODULE_2_DEV_ADDR;
	pgame_data->module_dev_address[3] = GAME_MODULE_3_DEV_ADDR;
	pgame_data->module_dev_address[4] = GAME_MODULE_4_DEV_ADDR;
	pgame_data->module_dev_address[5] = GAME_MODULE_5_DEV_ADDR;
	pgame_data->module_dev_address[6] = GAME_MODULE_6_DEV_ADDR;
	pgame_data->module_dev_address[7] = GAME_MODULE_7_DEV_ADDR;
	pgame_data->module_dev_address[8] = GAME_MODULE_8_DEV_ADDR;
	pgame_data->module_dev_address[9] = GAME_MODULE_9_DEV_ADDR;
	pgame_data->module_dev_address[10] = GAME_MODULE_10_DEV_ADDR;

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



uint16_t app_mm_get_mod_conn_mask(void)
{
	return game_data.conn_modules_mask;
}


/*!**********************************************************************************
 * @fn		void app_set_game_status(GAME_STATUS_t status, uint8_t module_pos)
 *
 * @brief	application function that sets the game status (active, not active)
 * 			for a specific module position (1-11)
 *
 * @note
 *
 * @param	status		: GAME_END = inactive (end game)
 * 					  	  GAME_START = active (start game)
 * @param	module_pos	: the physical position of the game module (1-11)
 *
 * @return 	NULL
 *
 ************************************************************************************/
void app_set_game_status(GAME_STATUS_t status, uint8_t module_pos)
{
	Data_Structure_MainModule_TypeDef *app_data	= &main_module_data;

	uint8_t dev_addr;
	uint8_t status_reg;

	//get device address, tied to its physical position.
	dev_addr = get_dev_addr_from_pos(module_pos);

	//update status byte with start/end bit
	uint8_t *p_app_data = &((uint8_t *)app_data)[MM_GAME_MOD_1_STATUS_REG + (module_pos - 1)];

	if (status == GAME_START)
	{
	    *p_app_data |= MM_GAME_MOD_STATUS_ACTIVE_MASK;
	}
	else
	{
	    *p_app_data &= ~MM_GAME_MOD_STATUS_ACTIVE_MASK;
	}

	//get status register of the module to update
	status_reg = MM_GAME_MOD_1_STATUS_REG + (module_pos - MM_GAME_MOD_1_STATUS_SIZE);

	//transmit updated status byte
	i2c_write_IT(dev_addr, GM_GAME_STATUS_REG, status_reg, GM_GAME_STATUS_SIZE);

}

//TODO its currently a blocking function, make it IT
/*!**********************************************************************************
 * @fn		void app_set_game_status_all(GAME_STATUS_t status)
 *
 * @brief	application function that sets the game status (active, not active)
 * 			for all connected game modules.
 *
 * @note
 *
 * @param	status		: GAME_END = inactive (end game)
 * 					  	  GAME_START = active (start game)
 *
 * @return 	NULL
 *
 ************************************************************************************/
void app_set_game_status_all(GAME_STATUS_t status)
{
	Data_Structure_MainModule_TypeDef *app_data	= &main_module_data;

	//stitch together connected modules data
	uint16_t connected_modules = (uint16_t)app_data->CONN_MOD_LSB | ((uint16_t)app_data->CONN_MOD_MSB << 8);
	uint8_t dev_addr;
	uint8_t status_reg;

	for(uint8_t i = 0; i < MAX_GAME_MODULES; i++)
	{
		if((connected_modules >> i) & 0x01)
		{
			dev_addr = get_dev_addr_from_pos(i+1);

			//update status byte with start/end bit
			uint8_t *p_app_data = &((uint8_t *)app_data)[MM_GAME_MOD_1_STATUS_REG + i];

			if (status == GAME_START)
			{
				*p_app_data |= MM_GAME_MOD_STATUS_ACTIVE_MASK;
			}
			else
			{
				*p_app_data &= ~MM_GAME_MOD_STATUS_ACTIVE_MASK;
			}

			//get status register of the module to update
			status_reg = MM_GAME_MOD_1_STATUS_REG + i;

			//TODO MAKE A QUEUE so that all messages will be send (cannot chain i2c_write_IT together)
			//transmit updated status byte
			i2c_write(dev_addr, GM_GAME_STATUS_REG, status_reg, GM_GAME_STATUS_SIZE);
		}
	}
}

/*!**********************************************************************************
 * @fn		void app_set_gm_difficulty(uint16_t difficulty ,uint8_t module_pos)
 *
 * @brief	application function that sets the game module difficulty
 *
 * @note
 *
 * @param	difficulty	: difficulty of the game module as a 16bit value 0-65535
 *
 * @param	module_pos	: the physical position of the game module (1-11)
 *
 * @return 	NULL
 *
 ************************************************************************************/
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


/*!**********************************************************************************
 * @fn		void app_set_ext_rgb_led_color(uint32_t color)
 *
 * @brief	application function that sets the external led color
 *
 * @note	the external rgb led color data is stored in its corresponding register.
 * 			- MM_EXTERNAL_RGB_LED_REG
 *
 * @param	color	:	24bit rgb color
 * 						bit: 1-8 red
 * 						bit: 9-16 green
 * 						bit: 17-24 blue
 *
 * @return 	NULL
 *
 ************************************************************************************/
void app_mm_set_ext_rgb_led_color(uint32_t color)
{
	Data_Structure_MainModule_TypeDef *app_data	= &main_module_data;

	//extract individual 8 bit colors
	uint8_t red = (uint8_t)(color >> 16);
	uint8_t green = (uint8_t)(color >> 8);
	uint8_t blue = (uint8_t)color;

	//store individual colors in the registers
	((uint8_t *)app_data)[MM_EXTERNAL_RGB_LED_RED_REG] = red;
	((uint8_t *)app_data)[MM_EXTERNAL_RGB_LED_GREEN_REG] = green;
	((uint8_t *)app_data)[MM_EXTERNAL_RGB_LED_BLUE_REG] = blue;

	//set external rgb led color
	app_rgb_led_set_color(color);
}


/*!**********************************************************************************
 * @fn		uint32_t app_mm_get_ext_rgb_led_color(void)
 *
 * @brief	application function that returns the external rgb color
 *
 * @note	the external rgb led color data is read from its corresponding register.
 * 			- MM_EXTERNAL_RGB_LED_REG
 *
 * @return 	uint32_t color : 24bit rgb color
 *
 ************************************************************************************/
uint32_t app_mm_get_ext_rgb_led_color(void)
{

	Data_Structure_MainModule_TypeDef *app_data	= &main_module_data;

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

//TODO
uint8_t app_get_ext_rgb_led_red(void)
{
	return 0;
}

//TODO
uint8_t app_get_ext_rgb_led_green(void)
{
	return 0;
}

//TODO
uint8_t app_get_ext_rgb_led_blue(void)
{
	return 0;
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
