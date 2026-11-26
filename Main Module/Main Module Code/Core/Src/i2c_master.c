/*
 * i2c.c
 *
 *  Created on: 7 sep 2026
 *      Author: A_Wil
 */


#include "string.h"
#include <general_settings.h>
#include <i2c_master.h>
#include <main_module.h>


extern I2C_HandleTypeDef hi2c1;
extern Data_Structure_MainModule_TypeDef main_module_data;
extern Header_Frame_TypeDef header_frame;
extern Game_Data_TypeDef game_data;

uint8_t RxTxBufferHeader[MAX_QUEUE_SIZE][HEADER_FRAME_SIZE] = {0};
uint8_t RxTxBuffer[MAX_QUEUE_SIZE][MAX_BUFFER_SIZE] = {0};
uint8_t QueCounter = 0;

bool NewDataFlag = false;
bool RxTxBusyFlag = false;

static uint8_t transmit_step = 0;


void i2c_init(void)
{
	HAL_I2C_DeInit(&hi2c1);

	//TODO a scan needs to be added. The game modules needs to discover its dev address by reading a resistor
	hi2c1.Init.OwnAddress1 = (MAIN_MODULE_DEV_ADDR << 1);

	HAL_I2C_Init(&hi2c1);
}


// non blocking function
ErrorStatus i2c_read_IT(uint8_t DevAddress, uint8_t ReadAddr, uint8_t WriteToAddr, uint16_t RxSize)
{
	RxTxBusyFlag = true;

	uint8_t *pRxTxBuffer = (uint8_t*)&RxTxBufferHeader[QueCounter];

	pRxTxBuffer[HF_DEV_ADDR_REG]					= DevAddress;

	pRxTxBuffer[RW_INFO_REG] 						= RW_SET_READ | MSTR_DATA_MASK;										// set READ and data from master bit

	pRxTxBuffer[RW_ADDR_REG] 						= ReadAddr;															// set register address you want to read from (other)

	pRxTxBuffer[W_TO_R_FROM_ADDR_REG] 				= WriteToAddr;														// set the address you want to store data to (yourself)

	pRxTxBuffer[DATA_SIZE_MSB_REG] 					= RxSize >> 8;														// MSB size of data

	pRxTxBuffer[DATA_SIZE_LSB_REG] 					= RxSize & 0xFF;													// LSB size of data


	HAL_I2C_Master_Transmit_IT(&hi2c1, (DevAddress << 1), &pRxTxBuffer[HEADER_FRAME_REG], HEADER_FRAME_SIZE);

	return SUCCESS;
}

// non blocking function
ErrorStatus i2c_write_IT(uint8_t DevAddress, uint8_t WriteAddr, uint8_t ReadFromAddr, uint16_t TxSize)
{
	RxTxBusyFlag = true;

	uint8_t *pBuffer = (uint8_t*)&RxTxBuffer[QueCounter];

	uint8_t* pData = (uint8_t*)&main_module_data + ReadFromAddr;

	uint8_t *pRxTxBuffer = (uint8_t*)&RxTxBufferHeader[QueCounter];

	pRxTxBuffer[HF_DEV_ADDR_REG]					= DevAddress;

	pRxTxBuffer[RW_INFO_REG] 						= RW_SET_WRITE | MSTR_DATA_MASK;									// set WRITE and data from master bit

	pRxTxBuffer[RW_ADDR_REG] 						= WriteAddr;														// set register address you want to write to (other)

	pRxTxBuffer[W_TO_R_FROM_ADDR_REG] 				= ReadFromAddr;														// set the address you want to read data from (yourself)

	pRxTxBuffer[DATA_SIZE_MSB_REG] 					= TxSize >> 8;														// MSB size of data

	pRxTxBuffer[DATA_SIZE_LSB_REG] 					= TxSize & 0xFF;													// LSB size of data

	HAL_I2C_Master_Transmit_IT(&hi2c1, (DevAddress << 1), &pRxTxBuffer[HEADER_FRAME_REG], HEADER_FRAME_SIZE);

	memcpy(pBuffer, pData, TxSize);

	return SUCCESS;
}

//blocking function
//TODO UNTESTED
ErrorStatus i2c_read(uint8_t DevAddress, uint8_t ReadAddr, uint8_t WriteToAddr, uint16_t RxSize)
{
	RxTxBusyFlag = true;
	ErrorStatus error = 0;

	//check if RxSize is large enough
	uint8_t *pHframe = (uint8_t*)&header_frame;
	uint8_t *pGameData = (uint8_t*)&main_module_data;

	pHframe[HF_DEV_ADDR_REG]					= DevAddress;

	pHframe[RW_INFO_REG] 						= RW_SET_READ | MSTR_DATA_MASK;										// set READ and data from master bit

	pHframe[RW_ADDR_REG] 						= ReadAddr;															// set register address you want to read from (other)

	pHframe[W_TO_R_FROM_ADDR_REG] 				= WriteToAddr;														// set the address you want to store data to (yourself)

	pHframe[DATA_SIZE_MSB_REG] 					= RxSize >> 8;														// MSB size of data

	pHframe[DATA_SIZE_LSB_REG] 					= RxSize & 0xFF;													// LSB size of data


	error = HAL_I2C_Master_Transmit(&hi2c1, (DevAddress << 1), &pHframe[HEADER_FRAME_REG], HEADER_FRAME_SIZE, 10);

	error = HAL_I2C_Master_Receive(&hi2c1, (DevAddress << 1), &pGameData[WriteToAddr], RxSize, 10);

	if(error != SUCCESS)
	{
		return ERROR;
	}

	return SUCCESS;
}


//blocking function
//TODO UNTESTED
ErrorStatus i2c_write(uint8_t DevAddress, uint8_t WriteAddr, uint8_t ReadFromAddr, uint16_t TxSize)
{
	RxTxBusyFlag = true;

	//check if RxSize is large enough
	uint8_t *pHframe = (uint8_t*)&header_frame;
	uint8_t *pGameData = (uint8_t*)&main_module_data;

	pHframe[HF_DEV_ADDR_REG]					= DevAddress;

	pHframe[RW_INFO_REG] 						= RW_SET_WRITE | MSTR_DATA_MASK;									// set WRITE and data from master bit

	pHframe[RW_ADDR_REG] 						= WriteAddr;														// set register address you want to write to (other)

	pHframe[W_TO_R_FROM_ADDR_REG] 				= ReadFromAddr;														// set the address you want to send data from (yourself)

	pHframe[DATA_SIZE_MSB_REG] 					= TxSize >> 8;														// MSB size of data

	pHframe[DATA_SIZE_LSB_REG] 					= TxSize & 0xFF;													// LSB size of data


	HAL_I2C_Master_Transmit(&hi2c1, (DevAddress << 1), &pHframe[HEADER_FRAME_REG], HEADER_FRAME_SIZE, 10);

	HAL_I2C_Master_Transmit(&hi2c1, (DevAddress << 1), &pGameData[ReadFromAddr], TxSize, 10);


	return SUCCESS;
}


void HAL_I2C_MasterRxCpltCallback(I2C_HandleTypeDef *hi2c)
{

	//pointer to the main module data structure
	uint8_t *pData = (uint8_t *)&main_module_data;
//	uint8_t *pHframe = (uint8_t*)&header_frame;

	uint8_t *pBuffer = (uint8_t*)&RxTxBuffer[QueCounter];
	uint8_t *pBufferHeader = (uint8_t*)&RxTxBufferHeader[QueCounter];

	uint8_t DevAddress = pBufferHeader[HF_DEV_ADDR_REG];									//byte 1 contains the Device Address (game ID)

	uint8_t rwDRdyBit = pBufferHeader[RW_INFO_REG];											//byte 2 contains the read/write bit

	uint8_t ReadWriteAddr = pBufferHeader[RW_ADDR_REG];										//byte 3 contains the read/write reg address

	uint16_t size = ((uint16_t)pBufferHeader[DATA_SIZE_MSB_REG] << 8) | pBufferHeader[DATA_SIZE_LSB_REG];		//byte 5 and 6 contains the data size



	/********************************************
	* READ MODE (SLAVE WANTS TO READ)
	********************************************/
	if((rwDRdyBit & RW_MASK) == RW_SET_READ && transmit_step == 0)
	{
		HAL_I2C_Master_Transmit_IT(hi2c, (DevAddress << 1), &pData[ReadWriteAddr], size);

		//TODO move this out of the callback function
		memcpy(pBuffer, pData + ReadWriteAddr, size);

		transmit_step++;
	}

	/********************************************
	* WRITE MODE (SLAVE WANTS TO WRITE)
	********************************************/
	else if((rwDRdyBit & RW_MASK) == RW_SET_WRITE && transmit_step == 0)
	{
		HAL_I2C_Master_Receive_IT(hi2c, (DevAddress << 1), &pBuffer[0], size);

		transmit_step++;
	}
	else if(transmit_step == 1)
	{
		transmit_step = 0;

		QueCounter++;
		RxTxBusyFlag = false;
		NewDataFlag = true;

		//wrap around if the que hit the last segment
		if(QueCounter >= MAX_QUEUE_SIZE)
			QueCounter = 0;
	}

}

void HAL_I2C_MasterTxCpltCallback(I2C_HandleTypeDef *hi2c)
{
	//pointer to the main module data structure
	uint8_t *pData = (uint8_t *)&main_module_data;
//	uint8_t *pHframe = (uint8_t*)&header_frame;
//
	uint8_t *pBuffer = (uint8_t*)&RxTxBuffer[QueCounter];
	uint8_t *pBufferHeader = (uint8_t*)&RxTxBufferHeader[QueCounter];

	uint8_t DevAddress = pBufferHeader[HF_DEV_ADDR_REG];							//byte 1 contains the Device Address

	uint8_t rwDRdyBit = pBufferHeader[RW_INFO_REG];									//byte 2 contains the read/write bit

	uint8_t ReadFromWriteTo = pBufferHeader[W_TO_R_FROM_ADDR_REG];

	uint16_t size = ((uint16_t)pBufferHeader[DATA_SIZE_MSB_REG] << 8) | pBufferHeader[DATA_SIZE_LSB_REG];		//byte 5 and 6 contains the data size

	/********************************************
	* READ MODE (MASTER WANTS TO READ)
	********************************************/
	if((rwDRdyBit & RW_MASK) == RW_SET_READ && transmit_step == 0)
	{
		HAL_I2C_Master_Receive_IT(hi2c, (DevAddress << 1), &pBuffer[0], size);

		transmit_step++;
	}
	/********************************************
	* WRITE MODE (MASTER WANTS TO WRITE)
	********************************************/
	else if((rwDRdyBit & RW_MASK) == RW_SET_WRITE && transmit_step == 0)
	{
		HAL_I2C_Master_Transmit_IT(hi2c, (DevAddress << 1), &pData[ReadFromWriteTo], size);

		transmit_step++;
	}
	else if(transmit_step == 1)
	{
		transmit_step = 0;

		QueCounter++;
		RxTxBusyFlag = false;
		NewDataFlag = true;

		//wrap around if the que hit the last segment
		if(QueCounter >= MAX_QUEUE_SIZE)
			QueCounter = 0;
	}

}

// Foutafhandeling voor busfouten
void HAL_I2C_ErrorCallback(I2C_HandleTypeDef *hi2c)
{

}
