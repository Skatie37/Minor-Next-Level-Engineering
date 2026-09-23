/*
 * led2.c
 *
 *  Created on: 6 sep 2026
 *      Author: A_Wil
 */




#include "led.h"
#include "pwm.h"
#include "timer.h"

void update(LED_HandleTypeDef* hled)
{
	//clamp brightness_acc
	if (hled->brightness_acc < 0.0f)
		hled->brightness_acc = 0.0f;
	if (hled->brightness_acc > 255.0f)
		hled->brightness_acc = 255.0f;

	uint8_t brightness = (uint8_t)hled->brightness_acc;

	if (hled->polarity == LED_COMMON_ANODE)
		brightness = 255 - brightness;

	//brightness as a fraction
	float fraction = (float)brightness / 255.0f;

	pwm_set(hled->htim, hled->channel, hled->refresh_rate, fraction);

}

void led_init(LED_HandleTypeDef* hled, TIM_HandleTypeDef* htim, uint32_t channel)
{
	hled->htim = 				htim;
	hled->mode = 				LED_MODE_IDLE;
	hled->polarity = 			LED_COMMON_ANODE;					//default
	hled->channel = 			channel;
	hled->mode_brightness = 	0;
	hled->brightness_acc = 		0.0f;
	hled->refresh_rate = 		1000;								//changing the refresh rate changes the refresh rate of all leds on that timer

	update(hled);
}

void led_do(LED_HandleTypeDef *hled)
{

	if(!timer_is_flag(T1MS))
		return;

	bool update_needed = false;

	switch(hled->mode)
	{
	case LED_MODE_FADE_IN:
		hled->steps_remaining--;
		hled->brightness_acc += hled->step_per_ms;
		update_needed = true;

		if(hled->steps_remaining == 0)
		{
			hled->brightness_acc = (float)hled->mode_brightness;
			hled->mode = LED_MODE_IDLE;
		}
		break;

	case LED_MODE_FADE_OUT:
		hled->steps_remaining--;
		hled->brightness_acc -= hled->step_per_ms;
		update_needed = true;

		if(hled->steps_remaining == 0)
		{
			hled->brightness_acc = 0.0f;
			hled->mode = LED_MODE_IDLE;
		}
		break;

	case LED_MODE_PULSE:
		update_needed = true;
		if(hled->direction == true)
		{
			hled->brightness_acc += hled->step_per_ms;

			if(hled->brightness_acc >= hled->mode_brightness)
			{
				hled->brightness_acc = hled->mode_brightness;
				hled->direction = false;
			}

		}
		else
		{
			hled->brightness_acc -= hled->step_per_ms;

			if(hled->brightness_acc <= 0.0f)
			{
				hled->brightness_acc = 0.0f;
				hled->direction = true;
			}
		}
		break;

	case LED_MODE_IDLE:
	default:
		//do nothing
		break;
	}

	if(update_needed)
		update(hled);

}

//brightness between 0-255
//speed in ms

void led_set(LED_HandleTypeDef *hled, LED_ModeTypeDef mode, uint8_t mode_brightness, uint16_t speed)
{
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

	/*
	 *	speed = steps
	 *	brightnes / speed

	 * steps remaining
	 */
	if(speed == 0 && mode != LED_MODE_IDLE)
		speed = 1;

	hled->mode = mode;

	if (mode == LED_MODE_FADE_IN)
	{
		hled->brightness_acc = 0.0f;
		hled->steps_remaining = speed;
		hled->mode_brightness = mode_brightness;
		hled->step_per_ms = (float)mode_brightness / (float)speed;
	}
	else if (mode == LED_MODE_FADE_OUT)
	{
		hled->brightness_acc = (float)mode_brightness;
		hled->steps_remaining = speed;
		hled->mode_brightness = 0;
		hled->step_per_ms = (float)mode_brightness / (float)speed;
	}
	else if(mode == LED_MODE_PULSE)
	{
		hled->brightness_acc = 0.0f;
		hled->mode_brightness = mode_brightness;
		hled->step_per_ms = (float)mode_brightness / (float)speed;
		hled->direction = true;
	}
	else if (mode == LED_MODE_IDLE)
	{
		hled->brightness_acc = 0;

		update(hled);
	}

}
//the 3 PWM channels used for the rgb led must be from the same timer
void led_rgb_init(RGB_HandleTypeDef* hrgb, TIM_HandleTypeDef* htim, uint32_t channel_R, uint32_t channel_G, uint32_t channel_B)
{
	led_init(&hrgb->hledR, htim, channel_R);
	led_init(&hrgb->hledG, htim, channel_G);
	led_init(&hrgb->hledB, htim, channel_B);
}

void led_rgb_do(RGB_HandleTypeDef *hrgb)
{
	led_do(&hrgb->hledR);
	led_do(&hrgb->hledG);
	led_do(&hrgb->hledB);
}

void led_rgb_set(RGB_HandleTypeDef *hrgb, LED_ModeTypeDef mode, uint32_t color, uint8_t brightness, uint16_t speed)
{

	if(brightness == 0)
		brightness = 1;

    // extract RGB components (0–255)
    uint8_t r = (color >> 16) & 0xFF;
    uint8_t g = (color >> 8)  & 0xFF;
    uint8_t b =  color        & 0xFF;

    float factor = (float)brightness/255.0f;

    r = (uint8_t)(r * factor);
    g = (uint8_t)(g * factor);
	b = (uint8_t)(b * factor);

	led_set(&hrgb->hledR, mode, r, speed);
	led_set(&hrgb->hledG, mode, g, speed);
	led_set(&hrgb->hledB, mode, b, speed);
}
