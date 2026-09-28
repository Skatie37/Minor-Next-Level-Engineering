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

extern uint8_t RxTxBufferHeader[MAX_QUEUE_SIZE][HEADER_FRAME_SIZE];
extern uint8_t RxTxBuffer[MAX_QUEUE_SIZE][MAX_BUFFER_SIZE];
extern uint8_t QueCounter;
extern bool NewDataFlag;

uint8_t comm_process_counter = 0;

Data_Structure_TypeDef main_module_data = {0};
Header_Frame_TypeDef header_frame = {0};
Game_Data_TypeDef game_data = {0};

extern I2C_HandleTypeDef hi2c1;


/*****************************************
 * LOCAL FUNCTION DEFINES
 ****************************************/
//bool mm_get_drdy(uint8_t DevAddress);



void app_mm_init(void)
{
	Data_Structure_TypeDef *app_data 	= &main_module_data;
	Game_Data_TypeDef *pgame_data = &game_data;


	//TODO temp dev addr
	app_data->MODULE_ID 				= MODULE_DEV_ADDR;

	app_data->DUMMY_ADDR_1 				= 0x11;
	app_data->DUMMY_ADDR_2 				= 0x22;
	app_data->DUMMY_ADDR_3 				= 0x33;
	app_data->DUMMY_ADDR_4 				= 0x44;
	app_data->DUMMY_ADDR_5 				= 0x55;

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
void app_mm_scan_modules(Game_Data_TypeDef *pgame_data)
{
	HAL_StatusTypeDef status;
	//reset the connected module mask
	pgame_data->conn_modules_mask = 0;

	//scan all the game modules for their position
	for(uint8_t i = 0; i < MAX_GAME_MODULES; i++)
	{
		uint8_t device_address = GAME_MODULE_1_DEV_ADDR + i;

		status = HAL_I2C_IsDeviceReady(&hi2c1, (device_address << 1), 5, 10);

		if(status == HAL_OK)
		{
			//store connected modules as a bitmask
			// +1 because the game module is on the first mask position
			pgame_data->conn_modules_mask |= ((uint16_t)0x01 << (i + 1));
		}
	}


	//TODO ADD CHECK FOR IF NO MODULE IS READY
}



uint16_t app_mm_get_mod_conn_mask(void)
{
	return game_data.conn_modules_mask;
}

