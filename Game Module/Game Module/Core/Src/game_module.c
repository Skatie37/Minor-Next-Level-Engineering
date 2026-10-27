/*
 * game_module.c
 *
 *  Created on: 19 sep 2026
 *      Author: A_Wil
 */




#include <game_module.h>
#include <general_settings.h>
#include <i2c_slave.h>
#include "string.h"

extern uint8_t RxTxBufferHeader[MAX_QUEUE_SIZE][HEADER_FRAME_SIZE];
extern uint8_t RxTxBuffer[MAX_QUEUE_SIZE][MAX_BUFFER_SIZE];
extern uint8_t QueCounter;
extern bool NewDataFlag;

uint8_t comm_process_counter = 0;

Data_Structure_GameModule_TypeDef game_module_data = {0};
Header_Frame_TypeDef header_frame = {0};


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
	if (comm_process_counter >= MAX_QUEUE_SIZE)
	{
		comm_process_counter = 0;
	}

	if(comm_process_counter == QueCounter)
		NewDataFlag = false;
}

void app_gm_init(void)
{
	Header_Frame_TypeDef *pHframe = &header_frame;
	Data_Structure_GameModule_TypeDef *app_data = &game_module_data;

	pHframe->Device_address 			= MODULE_DEV_ADDR;

	app_data->DEV_ADDR					= MODULE_DEV_ADDR;

	app_data->DUMMY_ADDR_1 				= 0x11;	//17
// dummy addr doesnt exist
	app_data->DUMMY_ADDR_3 				= 0x33;	//51
	app_data->DUMMY_ADDR_4 				= 0x44; //68
	app_data->DUMMY_ADDR_5 				= 0x55;	//85
}

void app_get_ss_timer(void)
{

}
