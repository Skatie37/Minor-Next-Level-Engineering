/*
 * i2c.c
 *
 *  Created on: 7 sep 2026
 *      Author: A_Wil
 */



#include "string.h"

#include <general_settings.h>
#include <i2c_slave.h>
#include <game_module.h>


extern I2C_HandleTypeDef hi2c2;

extern Data_Structure_GameModule_TypeDef game_module_data;

static I2C_MODE_TypeDef step = MASTER_FIRST_TRIG;

//buffers for the outgoing messages from the slave to the maste (both read and write initiated by the slave)
uint8_t OutgoingHeaderQueue[MAX_QUEUE_SIZE_2][HEADER_FRAME_SIZE];
uint8_t OutgoingBufferQueue[MAX_QUEUE_SIZE_2][MAX_BUFFER_SIZE];

//buffer for the incoming messages from the master to the slave (both read and write initiated by the master)
uint8_t RxTxBufferHeader[MAX_QUEUE_SIZE_1][HEADER_FRAME_SIZE] = {0};
uint8_t RxTxBuffer[MAX_QUEUE_SIZE_1][MAX_BUFFER_SIZE] = {0};

uint8_t RxTxQueCounter = 0;

bool NewDataFlag = false;
bool RxTxBusyFlag = false;


void i2c_init(void)
{
	HAL_I2C_DeInit(&hi2c2);

	Data_Structure_GameModule_TypeDef *app_data = &game_module_data;

	hi2c2.Init.OwnAddress1 = (app_data->DEV_ADDR << 1);

	HAL_I2C_Init(&hi2c2);

	HAL_I2C_EnableListen_IT(&hi2c2);
}


// NON BLOCKING READ FUNCTION
ErrorStatus i2c_read_IT(uint8_t ReadFromAddr, uint8_t WriteToAddr, uint16_t RxSize)
{
	if(RxTxBusyFlag == true)
		return ERROR;

	RxTxBusyFlag = true;

	Data_Structure_GameModule_TypeDef *app_data = &game_module_data;

	uint8_t *pRxTxBuffer = (uint8_t*)&RxTxBufferHeader[RxTxQueCounter];

	step = SLAVE_FIRST_TRIG;

	//target device address
	pRxTxBuffer[HF_DEV_ADDR_REG]						= app_data->DEV_ADDR;

	//set READ bit and DATA READY bit
	pRxTxBuffer[RW_INFO_REG] 							= RW_SET_READ | DRDY_RDY;

	// set register address you want to read from
	pRxTxBuffer[RW_ADDR_REG] 							= ReadFromAddr;

	// set register address you want to store the data to
	pRxTxBuffer[W_TO_R_FROM_ADDR_REG] 					= WriteToAddr;

	// MSB size of data
	pRxTxBuffer[DATA_SIZE_MSB_REG] 						= RxSize >> 8;

	// LSB size of data
	pRxTxBuffer[DATA_SIZE_LSB_REG] 						= RxSize & 0xFF;

	//trigger interrupt
	HAL_GPIO_WritePin(I2C_SLAVE_INT_GPIO_Port, I2C_SLAVE_INT_Pin, SET);


	return SUCCESS;
}

// NON BLOCKING WRITE FUNCTION
ErrorStatus i2c_write_IT(uint8_t WriteToAddr, uint8_t ReadFromAddr, uint16_t TxSize)
{
	if(RxTxBusyFlag == true)
		return ERROR;

	RxTxBusyFlag = true;

	uint8_t *pRxTxBuffer = (uint8_t*)&RxTxBufferHeader[RxTxQueCounter];
	uint8_t *pBuffer = (uint8_t*)&RxTxBuffer[RxTxQueCounter];

	Data_Structure_GameModule_TypeDef *app_data = &game_module_data;

	//todo clean this up
	uint8_t* pData = (uint8_t*)&game_module_data + ReadFromAddr;


	step = SLAVE_FIRST_TRIG;

	pRxTxBuffer[HF_DEV_ADDR_REG]					= app_data->DEV_ADDR;
	//set WRITE bit and DATA READY bit
	pRxTxBuffer[RW_INFO_REG] 						= RW_SET_WRITE | DRDY_RDY;

	pRxTxBuffer[RW_ADDR_REG] 						= WriteToAddr;														// set register address you want to write to.

	pRxTxBuffer[W_TO_R_FROM_ADDR_REG] 				= ReadFromAddr;														// set the address you want to send data from

	pRxTxBuffer[DATA_SIZE_MSB_REG] 					= TxSize >> 8;														// MSB size of data

	pRxTxBuffer[DATA_SIZE_LSB_REG] 					= TxSize & 0xFF;													// LSB size of data

	memcpy(pBuffer, pData, TxSize);

	//trigger interrupt
	HAL_GPIO_WritePin(I2C_SLAVE_INT_GPIO_Port, I2C_SLAVE_INT_Pin, SET);

	return SUCCESS;
}

void HAL_I2C_AddrCallback(I2C_HandleTypeDef *hi2c, uint8_t TransferDirection, uint16_t AddrMatchCode)
{
	uint8_t *pData = (uint8_t*)&game_module_data;

	uint8_t *pBuffer = (uint8_t*)&RxTxBuffer[RxTxQueCounter];
	uint8_t *pBufferHeader = (uint8_t*)&RxTxBufferHeader[RxTxQueCounter];

	uint8_t ReadWriteAddr = pBufferHeader[RW_ADDR_REG];

	uint8_t WriteToReadFromAddr = pBufferHeader[W_TO_R_FROM_ADDR_REG];

	uint16_t size = ((uint16_t)pBufferHeader[DATA_SIZE_MSB_REG] << 8) | pBufferHeader[DATA_SIZE_LSB_REG];

	switch(step)
	{
	case MASTER_FIRST_TRIG:
	case SLAVE_FIRST_TRIG:
		if(TransferDirection == I2C_DIRECTION_TRANSMIT)
		{
			HAL_I2C_Slave_Seq_Receive_IT(hi2c, &pBufferHeader[HEADER_FRAME_REG], HEADER_FRAME_SIZE, I2C_FIRST_AND_LAST_FRAME);

		}
		else if(TransferDirection == I2C_DIRECTION_RECEIVE)
		{
			HAL_I2C_Slave_Seq_Transmit_IT(hi2c, &pBufferHeader[HEADER_FRAME_REG], HEADER_FRAME_SIZE, I2C_FIRST_AND_LAST_FRAME);

			//reset int pin
			HAL_GPIO_WritePin(I2C_SLAVE_INT_GPIO_Port, I2C_SLAVE_INT_Pin, RESET);
		}

		break;

	case MASTER_SECOND_TRIG:
		/********************************************
		* WRITE MODE (MASTER WANTS TO WRITE)
		********************************************/
		if(TransferDirection == I2C_DIRECTION_TRANSMIT)
		{
			HAL_I2C_Slave_Seq_Receive_IT(hi2c, &pBuffer[0], size, I2C_FIRST_AND_LAST_FRAME);
		}
		/********************************************
		* READ MODE (MASTER WANTS TO READ)
		********************************************/
		else if(TransferDirection == I2C_DIRECTION_RECEIVE)
		{
			HAL_I2C_Slave_Seq_Transmit_IT(hi2c, &pData[ReadWriteAddr], size, I2C_FIRST_AND_LAST_FRAME);

			//TODO move this out of the callback function
			memcpy(pBuffer, pData + ReadWriteAddr, size);
		}

		break;

	case SLAVE_SECOND_TRIG:
		/********************************************
		* READ MODE (SLAVE WANTS TO READ)
		********************************************/
		if(TransferDirection == I2C_DIRECTION_TRANSMIT)
		{
			HAL_I2C_Slave_Seq_Receive_IT(hi2c, &pBuffer[0], size, I2C_FIRST_AND_LAST_FRAME);
		}
		/********************************************
		* WRITE MODE (SLAVE WANTS TO WRITE)
		********************************************/
		else if(TransferDirection == I2C_DIRECTION_RECEIVE)
		{
			HAL_I2C_Slave_Seq_Transmit_IT(hi2c, &pData[WriteToReadFromAddr], size, I2C_LAST_FRAME);
		}

		break;

	}
}



void HAL_I2C_SlaveTxCpltCallback(I2C_HandleTypeDef *hi2c)
{
	if(step == SLAVE_FIRST_TRIG)
	{
		uint8_t *pBufferHeader = (uint8_t*)&RxTxBufferHeader[RxTxQueCounter];

		step = SLAVE_SECOND_TRIG;

		//reset data ready bit to 0
		pBufferHeader[RW_INFO_REG] &= ~DRDY_MASK;
	}
	else
	{
		step = MASTER_FIRST_TRIG;

		//increment RxTxBuffer(Header) counter
		RxTxQueCounter++;
		RxTxBusyFlag = false;
		NewDataFlag = true;

		//wrap around if the que hit the last segment
		if(RxTxQueCounter >= MAX_QUEUE_SIZE_1)
			RxTxQueCounter = 0;
	}

}

void HAL_I2C_SlaveRxCpltCallback(I2C_HandleTypeDef *hi2c)
{
	if(step == MASTER_FIRST_TRIG)
	{
		step = MASTER_SECOND_TRIG;
	}
	else
	{
		step = MASTER_FIRST_TRIG;

		//increment RxTxBuffer(Header) counter
		RxTxQueCounter++;
		RxTxBusyFlag = false;
		NewDataFlag = true;

		//wrap around if the que hit the last segment
		if(RxTxQueCounter >= MAX_QUEUE_SIZE_1)
			RxTxQueCounter = 0;
	}
}

void HAL_I2C_ListenCpltCallback(I2C_HandleTypeDef *hi2c)
{
	HAL_I2C_EnableListen_IT(hi2c);
}

// Foutafhandeling voor busfouten
void HAL_I2C_ErrorCallback(I2C_HandleTypeDef *hi2c)
{
	HAL_I2C_EnableListen_IT(hi2c);
}
