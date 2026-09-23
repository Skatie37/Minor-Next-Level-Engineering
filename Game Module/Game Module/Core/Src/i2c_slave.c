/*
 * i2c.c
 *
 *  Created on: 7 sep 2026
 *      Author: A_Wil
 */



#include <general_settings.h>
#include <i2c_slave.h>
#include <game_module.h>

extern I2C_HandleTypeDef hi2c1;

I2C_MODE_TypeDef step = MASTER_FIRST_TRIG;

uint8_t count = 0;

extern Data_Structure_TypeDef game_module_data;
extern Header_Frame_TypeDef header_frame;


void i2c_init(void)
{
	HAL_I2C_DeInit(&hi2c1);

	//TODO a scan needs to be added. The game modules needs to discover its dev address by reading a resistor
	hi2c1.Init.OwnAddress1 = (GAME_MODULE_8_DEV_ADDR << 1);

	HAL_I2C_Init(&hi2c1);

}


/*	BLOCKING READ FUNCTION
 * 	1. send interrupt
 * param:
 * 	- adress to read
 * 	- size of the adress
 */
ErrorStatus i2c_read_IT(uint8_t ReadFromAddr, uint8_t WriteToAddr, uint16_t RxSize)
{
	//check if RxSize is large enough
	uint8_t *pHframe = (uint8_t*)&header_frame;


	step = SLAVE_FIRST_TRIG;

	//set READ bit and DATA READY bit
	pHframe[RW_DRDY_REG] 						= RW_SET_READ | DRDY_RDY;

	// set register address you want to read from
	pHframe[RW_ADDR_REG] 						= ReadFromAddr;

	// set register address you want to store the data to
	pHframe[W_TO_R_FROM_ADDR_REG] 				= WriteToAddr;

	// MSB size of data
	pHframe[DATA_SIZE_MSB_REG] 					= RxSize >> 8;

	// LSB size of data
	pHframe[DATA_SIZE_LSB_REG] 					= RxSize & 0xFF;

	//trigger interrupt
	HAL_GPIO_WritePin(SLAVE_INT_GPIO_Port, SLAVE_INT_Pin, SET);


	return SUCCESS;
}

/*	BLOCKING WRITE FUNCTION
 * 	1. send interrupt
 * param:
 * 	- write bit
 * 	- adress to write
 * 	- size of the adress
 */

ErrorStatus i2c_write_IT(uint8_t WriteToAddr, uint8_t ReadFromAddr, uint16_t TxSize)
{
	uint8_t *pHframe = (uint8_t*)&header_frame;

	step = SLAVE_FIRST_TRIG;

	//set WRITE bit and DATA READY bit
	pHframe[RW_DRDY_REG] 						= RW_SET_WRITE | DRDY_RDY;

	pHframe[RW_ADDR_REG] 						= WriteToAddr;														// set register address you want to write to.

	pHframe[W_TO_R_FROM_ADDR_REG] 				= ReadFromAddr;														// set the address you want to send data from

	pHframe[DATA_SIZE_MSB_REG] 					= TxSize >> 8;														// MSB size of data

	pHframe[DATA_SIZE_LSB_REG] 					= TxSize & 0xFF;													// LSB size of data

	//trigger interrupt
	HAL_GPIO_WritePin(SLAVE_INT_GPIO_Port, SLAVE_INT_Pin, SET);

	return SUCCESS;
}

void HAL_I2C_AddrCallback(I2C_HandleTypeDef *hi2c, uint8_t TransferDirection, uint16_t AddrMatchCode)
{
	uint8_t *pGameData = (uint8_t*)&game_module_data;
	uint8_t *pHframe = (uint8_t*)&header_frame;

	uint8_t ReadWriteAddr = pHframe[RW_ADDR_REG];
	uint8_t WriteToReadFromAddr = pHframe[W_TO_R_FROM_ADDR_REG];

	uint16_t size = ((uint16_t)pHframe[DATA_SIZE_MSB_REG] << 8) | pHframe[DATA_SIZE_LSB_REG];

	switch(step)
	{
	case MASTER_FIRST_TRIG:
		if(TransferDirection == I2C_DIRECTION_TRANSMIT)
		{
			// HERE COMES THE MASTER_READ AND MASTER_WRITE (both begin with a write, to send the discovery packet)

			HAL_I2C_Slave_Seq_Receive_IT(hi2c, &pHframe[HEADER_FRAME_REG], HEADER_FRAME_SIZE, I2C_FIRST_AND_LAST_FRAME);

		}
		/********************************************
		* READING DATA READY BIT (requested by the master)
		********************************************/
		else if(TransferDirection == I2C_DIRECTION_RECEIVE)
		{

			HAL_I2C_Slave_Seq_Transmit_IT(hi2c, &pHframe[RW_DRDY_REG], RW_DRDY_SIZE, I2C_FIRST_AND_LAST_FRAME);

//			step = SLAVE_FIRST_TRIG;
		}
		break;

	case MASTER_SECOND_TRIG:
		if(TransferDirection == I2C_DIRECTION_RECEIVE)
		{
			// IF READ BIT IS SEND, SET UP A SLAVE SEQ TRANSMIT_IT
			HAL_I2C_Slave_Seq_Transmit_IT(hi2c, &pGameData[ReadWriteAddr], size, I2C_FIRST_AND_LAST_FRAME);
		}
		else if(TransferDirection == I2C_DIRECTION_TRANSMIT)
		{
			// IF WRITE BIT IS SEND, SET UP SLAVE SEQ RECEIVE_IT
			HAL_I2C_Slave_Seq_Receive_IT(hi2c, &pGameData[ReadWriteAddr], size, I2C_FIRST_AND_LAST_FRAME);
		}
		break;

	case SLAVE_FIRST_TRIG:
		if(TransferDirection == I2C_DIRECTION_RECEIVE)
		{
			if((pHframe[RW_DRDY_REG] & RW_MASK) == RW_SET_READ)
			{
				HAL_I2C_Slave_Seq_Transmit_IT(hi2c, &pHframe[HEADER_FRAME_REG], HEADER_FRAME_SIZE, I2C_FIRST_AND_LAST_FRAME);
			}
			else if((pHframe[RW_DRDY_REG] & RW_MASK) == RW_SET_WRITE)
			{
				HAL_I2C_Slave_Seq_Transmit_IT(hi2c, &pHframe[HEADER_FRAME_REG], HEADER_FRAME_SIZE, I2C_FIRST_AND_LAST_FRAME);
			}
		}
		break;

	case SLAVE_SECOND_TRIG:

		if(TransferDirection == I2C_DIRECTION_TRANSMIT && (pHframe[RW_DRDY_REG] & RW_MASK) == RW_SET_READ)
		{
			HAL_I2C_Slave_Seq_Receive_IT(hi2c, &pGameData[WriteToReadFromAddr], size, I2C_FIRST_AND_LAST_FRAME);
		}
		else if(TransferDirection == I2C_DIRECTION_RECEIVE && (pHframe[RW_DRDY_REG] & RW_MASK) == RW_SET_WRITE)
		{
			HAL_I2C_Slave_Seq_Transmit_IT(hi2c, &pGameData[WriteToReadFromAddr], size, I2C_LAST_FRAME);
		}
		break;

	default:
	}

	//reset int pin
	HAL_GPIO_WritePin(SLAVE_INT_GPIO_Port, SLAVE_INT_Pin, RESET);

}



void HAL_I2C_SlaveTxCpltCallback(I2C_HandleTypeDef *hi2c)
{
	if(step == SLAVE_FIRST_TRIG)
	{
		uint8_t *pHframe = (uint8_t*)&header_frame;

		step = SLAVE_SECOND_TRIG;

		//reset data ready bit to 0
		pHframe[RW_DRDY_REG] &= ~DRDY_MASK;
	}

	else if(step == SLAVE_SECOND_TRIG)
	{
//		step = SLAVE_THIRD_TRIG;
	}
	else
		step = MASTER_FIRST_TRIG;


}

void HAL_I2C_SlaveRxCpltCallback(I2C_HandleTypeDef *hi2c)
{
	if(step == MASTER_FIRST_TRIG)
		step = MASTER_SECOND_TRIG;
	else
		step = MASTER_FIRST_TRIG;
}

void HAL_I2C_ListenCpltCallback(I2C_HandleTypeDef *hi2c)
{
//	uint8_t *pdata = spel_module_register_map;
	count++;
	HAL_I2C_EnableListen_IT(hi2c);

}

// Foutafhandeling voor busfouten
void HAL_I2C_ErrorCallback(I2C_HandleTypeDef *hi2c)
{
	HAL_I2C_EnableListen_IT(hi2c);
}
