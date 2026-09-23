/*
 * game_module.c
 *
 *  Created on: 19 sep 2026
 *      Author: A_Wil
 */




#include <game_module.h>
#include <general_settings.h>

Data_Structure_TypeDef game_module_data = {0};
Header_Frame_TypeDef header_frame = {0};


void app_gm_init(void)
{
	Header_Frame_TypeDef *pHframe = &header_frame;

	pHframe->Device_address = 			GAME_MODULE_8_DEV_ADDR;


	Data_Structure_TypeDef *app_data = &game_module_data;

	app_data->DUMMY_ADDR_1 				= 0x11;
	app_data->DUMMY_ADDR_2 				= 0x22;
	app_data->DUMMY_ADDR_3 				= 0x33;
	app_data->DUMMY_ADDR_4 				= 0x44;
	app_data->DUMMY_ADDR_5 				= 0xAC;


}
