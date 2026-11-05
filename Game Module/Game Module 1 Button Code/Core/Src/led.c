/*
 * led2.c
 *
 *  Created on: 6 sep 2026
 *      Author: A_Wil
 */


//CHANGED FOR GAME MODULE MAZE

#include "led.h"
#include "pwm.h"
#include "timer.h"

/*
 * LOCAL FUNCTIONS DEFINES
 */

void update(LED_HandleTypeDef* hled);



void led_init(LED_HandleTypeDef* hled, TIM_HandleTypeDef* htim, uint32_t channel)
{
	hled->htim = 				htim;
	hled->polarity = 			LED_COMMON_CATHODE;					//default
	hled->channel = 			channel;
	hled->brightness_cur = 		0.0f;

	update(hled);
}


void update(LED_HandleTypeDef* hled)
{
	//clamp brightness_acc
	if (hled->brightness_cur < 0.0f)
		hled->brightness_cur = 0.0f;
	if (hled->brightness_cur > 255.0f)
		hled->brightness_cur = 255.0f;

	uint8_t brightness = (uint8_t)hled->brightness_cur;

	if (hled->polarity == LED_COMMON_ANODE)
		brightness = 255 - brightness;

	//brightness as a fraction
	float fraction = (float)brightness / 2.55f ;

	pwm_set_dutycycle(hled->htim, hled->channel, (uint8_t)fraction);

}


//void led_do(LED_HandleTypeDef *hled)
//{
//
//	if(!timer_is_flag(T1MS))
//		return;
//
//	bool update_needed = false;
//
//	switch(hled->mode)
//	{
//	case LED_MODE_FADE_IN:
//		hled->steps_remaining--;
//		hled->brightness_acc += hled->step_per_ms;
//		update_needed = true;
//
//		if(hled->steps_remaining == 0)
//		{
//			hled->brightness_acc = (float)hled->mode_brightness;
//			hled->mode = LED_MODE_IDLE;
//		}
//		break;
//
//	case LED_MODE_FADE_OUT:
//		hled->steps_remaining--;
//		hled->brightness_acc -= hled->step_per_ms;
//		update_needed = true;
//
//		if(hled->steps_remaining == 0)
//		{
//			hled->brightness_acc = 0.0f;
//			hled->mode = LED_MODE_IDLE;
//		}
//		break;
//
//	case LED_MODE_PULSE:
//		update_needed = true;
//		if(hled->direction == true)
//		{
//			hled->brightness_acc += hled->step_per_ms;
//
//			if(hled->brightness_acc >= hled->mode_brightness)
//			{
//				hled->brightness_acc = hled->mode_brightness;
//				hled->direction = false;
//			}
//
//		}
//		else
//		{
//			hled->brightness_acc -= hled->step_per_ms;
//
//			if(hled->brightness_acc <= 0.0f)
//			{
//				hled->brightness_acc = 0.0f;
//				hled->direction = true;
//			}
//		}
//		break;
//
//	case LED_MODE_IDLE:
//	default:
//		//do nothing
//		break;
//	}
//
//	if(update_needed)
//		update(hled);
//
//}



//brightness between 0-255

void led_set_brightness(LED_HandleTypeDef *hled, float brightness)
{

	uint16_t channel = hled->channel;
	TIM_HandleTypeDef* htim = hled->htim;


	pwm_set_dutycycle(htim, channel, brightness);


}

//the 3 PWM channels used for the rgb led must be from the same timer
void led_rgb_init(RGB_HandleTypeDef* hrgb, TIM_HandleTypeDef* htim, uint32_t channel_R, uint32_t channel_G, uint32_t channel_B)
{
	led_init(&hrgb->hledR, htim, channel_R);
	led_init(&hrgb->hledG, htim, channel_G);
	led_init(&hrgb->hledB, htim, channel_B);
}


//brightness set from 0-100, adjusts the color value with a factor based upon brightness

void led_rgb_set_color(RGB_HandleTypeDef* hrgb, uint32_t color, float brightness)
{
    // extract RGB components (0–255)
	float r = (color >> 16) & 0xFF;
	float g = (color >> 8)  & 0xFF;
	float b =  color        & 0xFF;


    r = r * (brightness / 255.0f);
    g = g * (brightness / 255.0f);
    b = b * (brightness / 255.0f);

    led_set_brightness(&hrgb->hledR, r);
    led_set_brightness(&hrgb->hledG, g);
    led_set_brightness(&hrgb->hledB, b);

}


//void led_rgb_do(RGB_HandleTypeDef *hrgb)
//{
//	led_do(&hrgb->hledR);
//	led_do(&hrgb->hledG);
//	led_do(&hrgb->hledB);
//}


/*
 * modes:
 *
 * IDLE
 * PULSE
 * FADE_IN
 * FADE_OUT
 *	set speed (amount of steps per second determines the speed (led_do updates every 1MS)) 1000 steps is 1 sec
 *	we want speed in MS to mean the execuion speed
 *
 */

//void led_rgb_set(RGB_HandleTypeDef *hrgb, LED_ModeTypeDef mode, uint32_t color, uint8_t brightness, uint16_t speed)
//{
//
//	if(brightness == 0)
//		brightness = 1;
//
//    // extract RGB components (0–255)
//    uint8_t r = (color >> 16) & 0xFF;
//    uint8_t g = (color >> 8)  & 0xFF;
//    uint8_t b =  color        & 0xFF;
//
//    float factor = (float)brightness/255.0f;
//
//    r = (uint8_t)(r * factor);
//    g = (uint8_t)(g * factor);
//	b = (uint8_t)(b * factor);
//
//	led_set(&hrgb->hledR, mode, r, speed);
//	led_set(&hrgb->hledG, mode, g, speed);
//	led_set(&hrgb->hledB, mode, b, speed);
//}
