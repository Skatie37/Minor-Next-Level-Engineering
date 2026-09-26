/*
 * i2c.c
 *
 *  Created on: 7 sep 2026
 *      Author: A_Wil
 */



#include <general_settings.h>
#include <i2c_master.h>
#include <main_module.h>


extern I2C_HandleTypeDef hi2c1;
extern Data_Structure_TypeDef main_module_data;
extern Header_Frame_TypeDef header_frame;
extern Game_Data_TypeDef game_data;


uint8_t transmit_step = 0;


void i2c_init(void)
{



}

uint8_t count = 0;


// non blocking function
ErrorStatus i2c_read_IT(uint8_t DevAddress, uint8_t ReadAddr, uint8_t WriteToAddr, uint16_t RxSize)
{
	//check if RxSize is large enough
	uint8_t *pHframe = (uint8_t*)&header_frame;

	pHframe[DEV_ADDR_REG]						= DevAddress;

	pHframe[RW_DRDY_REG] 						= RW_SET_READ;														// set READ bit

	pHframe[RW_ADDR_REG] 						= ReadAddr;															// set register address you want to read from (other)

	pHframe[W_TO_R_FROM_ADDR_REG] 				= WriteToAddr;														// set the address you want to store data to (yourself)

	pHframe[DATA_SIZE_MSB_REG] 					= RxSize >> 8;														// MSB size of data

	pHframe[DATA_SIZE_LSB_REG] 					= RxSize & 0xFF;													// LSB size of data


	HAL_I2C_Master_Transmit_IT(&hi2c1, (DevAddress << 1), &pHframe[HEADER_FRAME_REG], HEADER_FRAME_SIZE);

	return SUCCESS;
}

// non blocking function
ErrorStatus i2c_write_IT(uint8_t DevAddress, uint8_t ReadAddr, uint8_t WriteToAddr, uint16_t RxSize)
{
	//check if RxSize is large enough
	uint8_t *pHframe = (uint8_t*)&header_frame;

	pHframe[DEV_ADDR_REG]						= DevAddress;

	pHframe[RW_DRDY_REG] 						= RW_SET_WRITE;														// set READ bit

	pHframe[RW_ADDR_REG] 						= ReadAddr;															// set register address you want to read from (other)

	pHframe[W_TO_R_FROM_ADDR_REG] 				= WriteToAddr;														// set the address you want to store data to (yourself)

	pHframe[DATA_SIZE_MSB_REG] 					= RxSize >> 8;														// MSB size of data

	pHframe[DATA_SIZE_LSB_REG] 					= RxSize & 0xFF;													// LSB size of data


	HAL_I2C_Master_Transmit_IT(&hi2c1, (DevAddress << 1), &pHframe[HEADER_FRAME_REG], HEADER_FRAME_SIZE);

	return SUCCESS;
}

//blocking function
ErrorStatus i2c_read(uint8_t DevAddress, uint8_t ReadAddr, uint8_t WriteToAddr, uint16_t RxSize)
{
	//check if RxSize is large enough
	uint8_t *pHframe = (uint8_t*)&header_frame;
	uint8_t *pGameData = (uint8_t*)&main_module_data;

	pHframe[DEV_ADDR_REG]						= DevAddress;

	pHframe[RW_DRDY_REG] 						= RW_SET_READ;														// set READ bit

	pHframe[RW_ADDR_REG] 						= ReadAddr;															// set register address you want to read from (other)

	pHframe[W_TO_R_FROM_ADDR_REG] 				= WriteToAddr;														// set the address you want to store data to (yourself)

	pHframe[DATA_SIZE_MSB_REG] 					= RxSize >> 8;														// MSB size of data

	pHframe[DATA_SIZE_LSB_REG] 					= RxSize & 0xFF;													// LSB size of data


	HAL_I2C_Master_Transmit(&hi2c1, (DevAddress << 1), &pHframe[HEADER_FRAME_REG], HEADER_FRAME_SIZE, 10);

	HAL_I2C_Master_Receive(&hi2c1, (DevAddress << 1), &pGameData[WriteToAddr], RxSize, 10);


	return SUCCESS;
}


//blocking function
ErrorStatus i2c_write(uint8_t DevAddress, uint8_t WriteAddr, uint8_t ReadFromAddr, uint16_t RxSize)
{
	//check if RxSize is large enough
	uint8_t *pHframe = (uint8_t*)&header_frame;
	uint8_t *pGameData = (uint8_t*)&main_module_data;

	pHframe[DEV_ADDR_REG]						= DevAddress;

	pHframe[RW_DRDY_REG] 						= RW_SET_WRITE;														// set READ bit

	pHframe[RW_ADDR_REG] 						= WriteAddr;														// set register address you want to write to (other)

	pHframe[W_TO_R_FROM_ADDR_REG] 				= ReadFromAddr;														// set the address you want to send data from (yourself)

	pHframe[DATA_SIZE_MSB_REG] 					= RxSize >> 8;														// MSB size of data

	pHframe[DATA_SIZE_LSB_REG] 					= RxSize & 0xFF;													// LSB size of data


	HAL_I2C_Master_Transmit(&hi2c1, (DevAddress << 1), &pHframe[HEADER_FRAME_REG], HEADER_FRAME_SIZE, 10);

	HAL_I2C_Master_Transmit(&hi2c1, (DevAddress << 1), &pGameData[ReadFromAddr], RxSize, 10);


	return SUCCESS;
}


void HAL_I2C_MasterRxCpltCallback(I2C_HandleTypeDef *hi2c)
{

	//pointer to the main module data structure
	uint8_t *pGameData = (uint8_t *)&main_module_data;
	uint8_t *pHframe = (uint8_t*)&header_frame;

	uint8_t DevAddress = pHframe[DEV_ADDR_REG];									//byte 1 contains the Device Address (game ID)

	uint8_t rwDRdyBit = pHframe[RW_DRDY_REG];									//byte 2 contains the read/write bit

	uint8_t ReadWriteAddr = pHframe[RW_ADDR_REG];								//byte 3 contains the read/write reg address

	//slave has to do this
//	uint8_t WriteToReadFromAddr = pBuffer[3];

	uint16_t size = ((uint16_t)pHframe[DATA_SIZE_MSB_REG] << 8) | pHframe[DATA_SIZE_LSB_REG];		//byte 4 and 5 contains the data size



//	if(game_data.int_available_flag != true)
//	{
//		if((rwDRdyBit & DRDY_MASK) != DRDY_RDY)
//		{
//			//if there is no data ready bit present, break out of the callback function
//			return;
//		}
//	}

	/********************************************
	* READ MODE (SLAVE WANTS TO READ)
	********************************************/
	if((rwDRdyBit & RW_MASK) == RW_SET_READ && transmit_step == 0)
	{
		HAL_I2C_Master_Transmit_IT(hi2c, (DevAddress << 1), &pGameData[ReadWriteAddr], size);

		transmit_step++;
	}

	/********************************************
	* WRITE MODE (SLAVE WANTS TO WRITE)
	********************************************/
	else if((rwDRdyBit & RW_MASK) == RW_SET_WRITE && transmit_step == 0)
	{
		HAL_I2C_Master_Receive_IT(hi2c, (DevAddress << 1), &pGameData[ReadWriteAddr], size);

		transmit_step++;
	}
	else if(transmit_step == 1)
	{
		transmit_step = 0;
//		game_data.slave_int_counter--;
//		game_data.int_available_flag = true;
//		game_data.conn_reading_drdy_flag = false;
	}

}

void HAL_I2C_MasterTxCpltCallback(I2C_HandleTypeDef *hi2c)
{
	//pointer to the main module data structure
	uint8_t *pGameData = (uint8_t *)&main_module_data;
	uint8_t *pHframe = (uint8_t*)&header_frame;

	uint8_t DevAddress = pHframe[DEV_ADDR_REG];									//byte 1 contains the Device Address

	uint8_t rwDRdyBit = pHframe[RW_DRDY_REG];									//byte 2 contains the read/write bit

//	uint8_t ReadWriteAddr = pHframe[RW_ADDR_REG];								//byte 3 contains the read/write reg address

	uint8_t ReadFromWriteTo = pHframe[W_TO_R_FROM_ADDR_REG];

	uint16_t size = ((uint16_t)pHframe[DATA_SIZE_MSB_REG] << 8) | pHframe[DATA_SIZE_LSB_REG];		//byte 4 and 5 contains the data size

	/********************************************
	* READ MODE (MASTER WANTS TO READ)
	********************************************/
	if((rwDRdyBit & RW_MASK) == RW_SET_READ && transmit_step == 0)
	{
		HAL_I2C_Master_Receive_IT(hi2c, (DevAddress << 1), &pGameData[ReadFromWriteTo], size);

		transmit_step++;
	}
	/********************************************
	* WRITE MODE (MASTER WANTS TO WRITE)
	********************************************/
	else if((rwDRdyBit & RW_MASK) == RW_SET_WRITE && transmit_step == 0)
	{
		HAL_I2C_Master_Transmit_IT(hi2c, (DevAddress << 1), &pGameData[ReadFromWriteTo], size);

		transmit_step++;
	}
	else if(transmit_step == 1)
	{
		transmit_step = 0;
	}

	count++;

}

// Foutafhandeling voor busfouten
void HAL_I2C_ErrorCallback(I2C_HandleTypeDef *hi2c)
{
	//decrement int counter
	game_data.slave_int_counter--;

	if(game_data.slave_int_counter > 0)
		game_data.int_available_flag = true;
}
