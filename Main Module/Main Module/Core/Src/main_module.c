/*
 * main_module.c
 *
 *  Created on: 19 sep 2026
 *      Author: A_Wil
 */



#include <general_settings.h>
#include <main_module.h>
#include <i2c_master.h>


Data_Structure_TypeDef main_module_data = {0};
Header_Frame_TypeDef header_frame = {0};
Game_Data_TypeDef game_data = {0};

extern I2C_HandleTypeDef hi2c1;

//On the left side its virtual register address
//On the right side the data present in the register
static uint16_t connected_module_mask = 0;

/*****************************************
 * LOCAL FUNCTION DEFINES
 ****************************************/
//bool mm_get_drdy(uint8_t DevAddress);



void app_mm_init(void)
{
	Data_Structure_TypeDef *app_data 	= &main_module_data;
	Game_Data_TypeDef *pgame_data = &game_data;


	//TODO temp dev addr
	app_data->MODULE_ID 				= MAIN_MODULE_DEV_ADDR;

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

	pgame_data->conn_reading_drdy_flag = false;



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

//app_mm_get_drdy_modules(conn_devices);


uint8_t mm_handle_int_data(Game_Data_TypeDef *pgame_data)
{
	uint8_t *pHframe = (uint8_t*)&header_frame;

	//check whos listening
	if(pgame_data->conn_reading_drdy_flag == false)
	{
		pgame_data->conn_reading_drdy_flag = true;
		//set flag for if we scanned or not if not we scan
		//add scanned modules into a bitmask
		app_mm_scan_modules(pgame_data);
		pgame_data->conn_module_read_mask = pgame_data->conn_modules_mask;

	}


	for(uint8_t i = 0; i < MAX_GAME_MODULES; i++)
	{
		//check if LSB is a 1
		if(pgame_data->conn_module_read_mask & (1 << i))
		{
			pgame_data->conn_module_read_mask &= ~(1 << i);
			HAL_I2C_Master_Receive_IT(&hi2c1, (pgame_data->module_dev_address[i] << 1), &pHframe[HEADER_FRAME_REG], HEADER_FRAME_SIZE);

			return 0;
		}
	}


	pgame_data->conn_reading_drdy_flag = false;

	return 0;
}

uint16_t app_mm_get_mod_conn_mask(void)
{
	return connected_module_mask;
}

