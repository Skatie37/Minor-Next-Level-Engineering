/*
 * app_addr_led.c
 *
 *  Created on: 12 nov 2026
 *      Author: A_Wil
 */


#include <app_addr_led.h>


/************************************************
 * SET BUTTON COLOR FUNCTIONS
 ************************************************/

void app_addr_led_set_button_color_white(void)
{
	// set button color in struct to white


	addr_led_set_color(0, WHITE, 50);
	addr_led_set_color(1, WHITE, 50);
	addr_led_set_color(2, WHITE, 50);
	addr_led_set_color(3, WHITE, 50);
	addr_led_set_color(4, WHITE, 50);
	addr_led_set_color(5, WHITE, 50);
	addr_led_set_color(6, WHITE, 50);
	addr_led_set_color(7, WHITE, 50);
}

void app_addr_led_set_button_color_black(void)
{
	addr_led_set_color(0, BLACK, 50);
	addr_led_set_color(1, BLACK, 50);
	addr_led_set_color(2, BLACK, 50);
	addr_led_set_color(3, BLACK, 50);
	addr_led_set_color(4, BLACK, 50);
	addr_led_set_color(5, BLACK, 50);
	addr_led_set_color(6, BLACK, 50);
	addr_led_set_color(7, BLACK, 50);
}

//application function that sets the addressable leds 1-8 (button) red at 50% brightness
void app_addr_led_set_button_color_red(void)
{
	addr_led_set_color(0, RED, 50);
	addr_led_set_color(1, RED, 50);
	addr_led_set_color(2, RED, 50);
	addr_led_set_color(3, RED, 50);
	addr_led_set_color(4, RED, 50);
	addr_led_set_color(5, RED, 50);
	addr_led_set_color(6, RED, 50);
	addr_led_set_color(7, RED, 50);
}

void app_addr_led_set_button_color_green(void)
{
	addr_led_set_color(0, GREEN, 50);
	addr_led_set_color(1, GREEN, 50);
	addr_led_set_color(2, GREEN, 50);
	addr_led_set_color(3, GREEN, 50);
	addr_led_set_color(4, GREEN, 50);
	addr_led_set_color(5, GREEN, 50);
	addr_led_set_color(6, GREEN, 50);
	addr_led_set_color(7, GREEN, 50);
}

void app_addr_led_set_button_color_blue(void)
{
	addr_led_set_color(0, BLUE, 50);
	addr_led_set_color(1, BLUE, 50);
	addr_led_set_color(2, BLUE, 50);
	addr_led_set_color(3, BLUE, 50);
	addr_led_set_color(4, BLUE, 50);
	addr_led_set_color(5, BLUE, 50);
	addr_led_set_color(6, BLUE, 50);
	addr_led_set_color(7, BLUE, 50);
}

void app_addr_led_set_button_color_yellow(void)
{
	addr_led_set_color(0, YELLOW, 50);
	addr_led_set_color(1, YELLOW, 50);
	addr_led_set_color(2, YELLOW, 50);
	addr_led_set_color(3, YELLOW, 50);
	addr_led_set_color(4, YELLOW, 50);
	addr_led_set_color(5, YELLOW, 50);
	addr_led_set_color(6, YELLOW, 50);
	addr_led_set_color(7, YELLOW, 50);
}

void app_addr_led_set_button_color_purple(void)
{
	addr_led_set_color(0, PURPLE, 50);
	addr_led_set_color(1, PURPLE, 50);
	addr_led_set_color(2, PURPLE, 50);
	addr_led_set_color(3, PURPLE, 50);
	addr_led_set_color(4, PURPLE, 50);
	addr_led_set_color(5, PURPLE, 50);
	addr_led_set_color(6, PURPLE, 50);
	addr_led_set_color(7, PURPLE, 50);
}

void app_addr_led_set_button_color_violet(void)
{
	addr_led_set_color(0, VIOLET, 50);
	addr_led_set_color(1, VIOLET, 50);
	addr_led_set_color(2, VIOLET, 50);
	addr_led_set_color(3, VIOLET, 50);
	addr_led_set_color(4, VIOLET, 50);
	addr_led_set_color(5, VIOLET, 50);
	addr_led_set_color(6, VIOLET, 50);
	addr_led_set_color(7, VIOLET, 50);
}

void app_addr_led_set_button_color_cyan(void)
{
	addr_led_set_color(0, CYAN, 50);
	addr_led_set_color(1, CYAN, 50);
	addr_led_set_color(2, CYAN, 50);
	addr_led_set_color(3, CYAN, 50);
	addr_led_set_color(4, CYAN, 50);
	addr_led_set_color(5, CYAN, 50);
	addr_led_set_color(6, CYAN, 50);
	addr_led_set_color(7, CYAN, 50);
}


/************************************************
 * SET LEDSTRIP COLOR FUNCTIONS
 ************************************************/


void app_addr_led_set_strip_color_white(void)
{
	// set strip color in struct to white

	addr_led_set_color(8, WHITE, 50);
	addr_led_set_color(9, WHITE, 50);
	addr_led_set_color(10, WHITE, 50);
	addr_led_set_color(11, WHITE, 50);
	addr_led_set_color(12, WHITE, 50);
	addr_led_set_color(13, WHITE, 50);
	addr_led_set_color(14, WHITE, 50);
	addr_led_set_color(15, WHITE, 50);
}

void app_addr_led_set_strip_color_black(void)
{
	addr_led_set_color(8, BLACK, 50);
	addr_led_set_color(9, BLACK, 50);
	addr_led_set_color(10, BLACK, 50);
	addr_led_set_color(11, BLACK, 50);
	addr_led_set_color(12, BLACK, 50);
	addr_led_set_color(13, BLACK, 50);
	addr_led_set_color(14, BLACK, 50);
	addr_led_set_color(15, BLACK, 50);
}

void app_addr_led_set_strip_color_red(void)
{
	addr_led_set_color(8, RED, 50);
	addr_led_set_color(9, RED, 50);
	addr_led_set_color(10, RED, 50);
	addr_led_set_color(11, RED, 50);
	addr_led_set_color(12, RED, 50);
	addr_led_set_color(13, RED, 50);
	addr_led_set_color(14, RED, 50);
	addr_led_set_color(15, RED, 50);
}

void app_addr_led_set_strip_color_green(void)
{
	addr_led_set_color(8, GREEN, 50);
	addr_led_set_color(9, GREEN, 50);
	addr_led_set_color(10, GREEN, 50);
	addr_led_set_color(11, GREEN, 50);
	addr_led_set_color(12, GREEN, 50);
	addr_led_set_color(13, GREEN, 50);
	addr_led_set_color(14, GREEN, 50);
	addr_led_set_color(15, GREEN, 50);
}

void app_addr_led_set_strip_color_blue(void)
{
	addr_led_set_color(8, BLUE, 50);
	addr_led_set_color(9, BLUE, 50);
	addr_led_set_color(10, BLUE, 50);
	addr_led_set_color(11, BLUE, 50);
	addr_led_set_color(12, BLUE, 50);
	addr_led_set_color(13, BLUE, 50);
	addr_led_set_color(14, BLUE, 50);
	addr_led_set_color(15, BLUE, 50);
}

void app_addr_led_set_strip_color_yellow(void)
{
	addr_led_set_color(8, YELLOW, 50);
	addr_led_set_color(9, YELLOW, 50);
	addr_led_set_color(10, YELLOW, 50);
	addr_led_set_color(11, YELLOW, 50);
	addr_led_set_color(12, YELLOW, 50);
	addr_led_set_color(13, YELLOW, 50);
	addr_led_set_color(14, YELLOW, 50);
	addr_led_set_color(15, YELLOW, 50);
}

void app_addr_led_set_strip_color_purple(void)
{
	addr_led_set_color(8, PURPLE, 50);
	addr_led_set_color(9, PURPLE, 50);
	addr_led_set_color(10, PURPLE, 50);
	addr_led_set_color(11, PURPLE, 50);
	addr_led_set_color(12, PURPLE, 50);
	addr_led_set_color(13, PURPLE, 50);
	addr_led_set_color(14, PURPLE, 50);
	addr_led_set_color(15, PURPLE, 50);
}

void app_addr_led_set_strip_color_violet(void)
{
	addr_led_set_color(8, VIOLET, 50);
	addr_led_set_color(9, VIOLET, 50);
	addr_led_set_color(10, VIOLET, 50);
	addr_led_set_color(11, VIOLET, 50);
	addr_led_set_color(12, VIOLET, 50);
	addr_led_set_color(13, VIOLET, 50);
	addr_led_set_color(14, VIOLET, 50);
	addr_led_set_color(15, VIOLET, 50);
}

void app_addr_led_set_strip_color_cyan(void)
{
	addr_led_set_color(8, CYAN, 50);
	addr_led_set_color(9, CYAN, 50);
	addr_led_set_color(10, CYAN, 50);
	addr_led_set_color(11, CYAN, 50);
	addr_led_set_color(12, CYAN, 50);
	addr_led_set_color(13, CYAN, 50);
	addr_led_set_color(14, CYAN, 50);
	addr_led_set_color(15, CYAN, 50);
}

