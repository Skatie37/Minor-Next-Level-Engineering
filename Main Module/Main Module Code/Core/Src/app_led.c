/*
 * app_led.c
 *
 *  Created on: 14 nov 2026
 *      Author: A_Wil
 */




#include <app_led.h>

extern TIM_HandleTypeDef htim1;
RGB_HandleTypeDef hrgb1;


void app_rgb_led_init(void)
{
	led_rgb_init(&hrgb1, &htim1, TIM_CHANNEL_2, TIM_CHANNEL_3, TIM_CHANNEL_1);
}



void app_rgb_led_set_color(uint32_t color)
{
	led_rgb_set_color(&hrgb1, color, 25);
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
