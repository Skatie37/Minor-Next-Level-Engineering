/*
 * app_led.c
 *
 *  Created on: 14 nov 2026
 *      Author: A_Wil
 */




#include <app_led.h>
#include <i2c_master.h>
#include <main_module.h>
#include <string.h>

extern Game_Data_TypeDef game_data;
extern Data_Structure_MainModule_TypeDef main_module_data;
extern TIM_HandleTypeDef htim1;
RGB_HandleTypeDef hrgb1;


void app_rgb_led_init(void)
{
	led_rgb_init(&hrgb1, &htim1, TIM_CHANNEL_2, TIM_CHANNEL_3, TIM_CHANNEL_1);
}





void app_rgb_led_set_color_red(void)
{
	led_rgb_set_color(&hrgb1, LED_RED, 25);
}

void app_rgb_led_set_color_green(void)
{
	led_rgb_set_color(&hrgb1, LED_GREEN, 25);
}

void app_rgb_led_set_color_blue(void)
{
	led_rgb_set_color(&hrgb1, LED_BLUE, 25);
}

/*!**********************************************************************************
 * @fn		void app_set_mm_ext_rgb_led_color(uint32_t color)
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
void app_set_mm_ext_rgb_led_color(uint32_t color)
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
	led_rgb_set_color(&hrgb1, color, 25);
}


/*!**********************************************************************************
 * @fn		uint32_t app_get_ext_rgb_led_color(void)
 *
 * @brief	application function that returns the external rgb color
 *
 * @note	the external rgb led color data is read from its corresponding register.
 * 			- MM_EXTERNAL_RGB_LED_REG
 *
 * @return 	uint32_t color : 24bit rgb color
 *
 ************************************************************************************/
uint32_t app_get_ext_rgb_led_color(void)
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

void app_set_gm_ext_rgb_led(uint8_t dev_addr)
{
	if (dev_addr < GAME_MODULE_1_DEV_ADDR || dev_addr > GAME_MODULE_11_DEV_ADDR)
	{
		return;	//todo add errorhandler
	}

	i2c_write(dev_addr, GM_EXTERNAL_RGB_LED_REG, MM_EXTERNAL_RGB_LED_REG, MM_EXTERNAL_RGB_LED_SIZE);
}


void app_set_gm_ext_rgb_led_play(void)
{
	Game_Data_TypeDef *pgame_data = &game_data;

	for (uint8_t i = 0; i < MAX_GAME_MODULES; i++)
	{
		if (pgame_data->level.game_module_ID[i] != 0)
		{
			app_set_gm_ext_rgb_led(get_dev_addr_from_pos(i + 1));
		}
	}
}



void app_set_mm_ext_rgb_led_random_play(void)
{
    Game_Data_TypeDef *pgame_data = &game_data;

    // Pick a random number from the valid external LED colors
    uint32_t random_number = get_random_number(0, (uint32_t)(EXT_LED_COLOR_COUNT - 1));
    uint32_t chosen_color = ext_led_colors[random_number];

    // Store the selected color in game_data
    pgame_data->external_led_color = chosen_color;

    // Apply the color to the main module external RGB LED
    app_set_mm_ext_rgb_led_color(chosen_color);
}

void app_mm_reset_ext_rgb_led(void)
{
	uint8_t *app_data = (uint8_t *)&main_module_data;

	memset(&app_data[MM_EXTERNAL_RGB_LED_REG], MM_EXTERNAL_RGB_LED_DEFAULT, MM_EXTERNAL_RGB_LED_SIZE);
}
