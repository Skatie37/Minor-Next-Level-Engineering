/*
 * led.h
 *
 *  Created on: 6 sep 2026
 *      Author: A_Wil
 */

#ifndef INC_LED_H_
#define INC_LED_H_

#include "stm32f0xx_hal.h"
#include "stdbool.h"

#define LED_BLACK 		0x000000
#define LED_RED 		0xff0000
#define LED_GREEN 		0x00ff00
#define LED_BLUE 		0x0000ff
#define LED_YELLOW 		0xffff00
#define LED_VIOLET 		0xff00ff
#define LED_CYAN 		0x00ffff
#define LED_WHITE 		0xffffff
#define LED_ORANGE		0xFF3000
#define LED_PURPLE		0xC020F0
#define LED_INDIGO		0x4B0082

typedef enum
{
	LED_MODE_IDLE = 0,
	LED_MODE_FADE_IN,
	LED_MODE_FADE_OUT,
	LED_MODE_PULSE
} LED_ModeTypeDef;

typedef enum
{
	LED_COMMON_ANODE = 0,								//default
	LED_COMMON_CATHODE
}LED_PolarityTypedef;


typedef struct
{
	TIM_HandleTypeDef* 	htim;
	LED_ModeTypeDef		mode;
	LED_PolarityTypedef	polarity;
	uint32_t 			channel;
	uint32_t 			refresh_rate;					//changing the refresh rate changes the refresh rate of all leds on that timer

	float	 			brightness_cur;					//current brightness


} LED_HandleTypeDef;

typedef struct
{
	LED_HandleTypeDef	hledR;							//handle for the Red led
	LED_HandleTypeDef	hledG;							//handle for the Green led
	LED_HandleTypeDef	hledB;							//handle for the Blue led

} RGB_HandleTypeDef;


void led_init(LED_HandleTypeDef* hled, TIM_HandleTypeDef* htim, uint32_t channel);
void led_set_brightness(LED_HandleTypeDef *hled, float brightness);
void led_rgb_init(RGB_HandleTypeDef* hrgb, TIM_HandleTypeDef* htim, uint32_t channel_R, uint32_t channel_G, uint32_t channel_B);
void led_rgb_set_color(RGB_HandleTypeDef* hrgb, uint32_t color, float brightness);


#endif /* INC_LED_H_ */


