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

	for(uint8_t i = 0; i < BUTTON_LED_COUNT; i++)
	{
		addr_led_set_color(i, WHITE, BUTTON_BRIGHTNESS);
	}
}

void app_addr_led_set_button_color_black(void)
{
	for(uint8_t i = 0; i < BUTTON_LED_COUNT; i++)
	{
		addr_led_set_color(i, BLACK, BUTTON_BRIGHTNESS);
	}
}

//application function that sets the addressable leds 1-8 (button) red at 50% brightness
void app_addr_led_set_button_color_red(void)
{
	for(uint8_t i = 0; i < BUTTON_LED_COUNT; i++)
	{
		addr_led_set_color(i, RED, BUTTON_BRIGHTNESS);
	}
}

void app_addr_led_set_button_color_green(void)
{
	for(uint8_t i = 0; i < BUTTON_LED_COUNT; i++)
	{
		addr_led_set_color(i, GREEN, BUTTON_BRIGHTNESS);
	}
}

void app_addr_led_set_button_color_blue(void)
{
	for(uint8_t i = 0; i < BUTTON_LED_COUNT; i++)
	{
		addr_led_set_color(i, BLUE, BUTTON_BRIGHTNESS);
	}
}

void app_addr_led_set_button_color_yellow(void)
{
	for(uint8_t i = 0; i < BUTTON_LED_COUNT; i++)
	{
		addr_led_set_color(i, YELLOW, BUTTON_BRIGHTNESS);
	}
}

void app_addr_led_set_button_color_purple(void)
{
	for(uint8_t i = 0; i < BUTTON_LED_COUNT; i++)
	{
		addr_led_set_color(i, PURPLE, BUTTON_BRIGHTNESS);
	}
}

void app_addr_led_set_button_color_violet(void)
{
	for(uint8_t i = 0; i < BUTTON_LED_COUNT; i++)
	{
		addr_led_set_color(i, VIOLET, BUTTON_BRIGHTNESS);
	}
}

void app_addr_led_set_button_color_cyan(void)
{
	for(uint8_t i = 0; i < BUTTON_LED_COUNT; i++)
	{
		addr_led_set_color(i, CYAN, BUTTON_BRIGHTNESS);
	}
}


/************************************************
 * SET LEDSTRIP COLOR FUNCTIONS
 ************************************************/

void app_addr_led_set_strip_color(uint32_t color)
{
	for(uint8_t i = BUTTON_LED_COUNT; i < STRIP_LED_COUNT + BUTTON_LED_COUNT; i++)
	{
		addr_led_set_color(i, color, STRIP_BRIGHTNESS);
	}
}

void app_addr_led_set_strip_color_white(void)
{
	// set strip color in struct to white

	for(uint8_t i = BUTTON_LED_COUNT; i < STRIP_LED_COUNT + BUTTON_LED_COUNT; i++)
	{
		addr_led_set_color(i, WHITE, STRIP_BRIGHTNESS);
	}
}

void app_addr_led_set_strip_color_black(void)
{
	for(uint8_t i = BUTTON_LED_COUNT; i < STRIP_LED_COUNT + BUTTON_LED_COUNT; i++)
	{
		addr_led_set_color(i, BLACK, STRIP_BRIGHTNESS);
	}
}

void app_addr_led_set_strip_color_red(void)
{
	for(uint8_t i = BUTTON_LED_COUNT; i < STRIP_LED_COUNT + BUTTON_LED_COUNT; i++)
	{
		addr_led_set_color(i, RED, STRIP_BRIGHTNESS);
	}
}

void app_addr_led_set_strip_color_green(void)
{
	for(uint8_t i = BUTTON_LED_COUNT; i < STRIP_LED_COUNT + BUTTON_LED_COUNT; i++)
	{
		addr_led_set_color(i, GREEN, STRIP_BRIGHTNESS);
	}
}

void app_addr_led_set_strip_color_blue(void)
{
	for(uint8_t i = BUTTON_LED_COUNT; i < STRIP_LED_COUNT + BUTTON_LED_COUNT; i++)
	{
		addr_led_set_color(i, BLUE, STRIP_BRIGHTNESS);
	}
}

void app_addr_led_set_strip_color_yellow(void)
{
	for(uint8_t i = BUTTON_LED_COUNT; i < STRIP_LED_COUNT + BUTTON_LED_COUNT; i++)
	{
		addr_led_set_color(i, YELLOW, STRIP_BRIGHTNESS);
	}
}

void app_addr_led_set_strip_color_purple(void)
{
	for(uint8_t i = BUTTON_LED_COUNT; i < STRIP_LED_COUNT + BUTTON_LED_COUNT; i++)
	{
		addr_led_set_color(i, PURPLE, STRIP_BRIGHTNESS);
	}
}

void app_addr_led_set_strip_color_violet(void)
{
	for(uint8_t i = BUTTON_LED_COUNT; i < STRIP_LED_COUNT + BUTTON_LED_COUNT; i++)
	{
		addr_led_set_color(i, VIOLET, STRIP_BRIGHTNESS);
	}
}

void app_addr_led_set_strip_color_cyan(void)
{
	for(uint8_t i = BUTTON_LED_COUNT; i < STRIP_LED_COUNT + BUTTON_LED_COUNT; i++)
	{
		addr_led_set_color(i, CYAN, STRIP_BRIGHTNESS);
	}
}

