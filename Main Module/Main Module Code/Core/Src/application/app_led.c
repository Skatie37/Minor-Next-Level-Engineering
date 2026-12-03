/*
 * app_led.c
 *
 *  Created on: 14 nov 2026
 *      Author: A_Wil
 */



#include "string.h"

#include <mm_register.h>
#include <app_led.h>
#include <i2c_master.h>
#include <main_module.h>

extern Game_Data_TypeDef game_data;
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
	led_color_t led_color =
	{
		.red   = (uint8_t)(color >> 16),
		.green = (uint8_t)(color >> 8),
		.blue  = (uint8_t)color
	};

	// store individual colors in the registers
	mm_reg_set_external_led_color(led_color);

	// set external rgb led color
	led_rgb_set_color(&hrgb1, color, 25);
}



void app_set_gm_ext_rgb_led_play(void)
{
	Game_Data_TypeDef *pgame_data = &game_data;

	for (uint8_t i = 0; i < MAX_GAME_MODULES; i++)
	{
		if (pgame_data->level.game_module_ID[i] != 0)
		{
			mm_reg_write_external_rgb_led(i);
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

