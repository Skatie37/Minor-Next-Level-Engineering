/*
 * app_led.h
 *
 *  Created on: 14 nov 2026
 *      Author: A_Wil
 */

#ifndef INC_APP_LED_H_
#define INC_APP_LED_H_


#include <led.h>



/********************************************
 * GLOBAL FUNCTION PROTOTYPES
 *******************************************/
void app_rgb_led_init(void);
void app_rgb_led_set_color_red(void);
void app_rgb_led_set_color_green(void);
void app_rgb_led_set_color_blue(void);

void app_set_ext_rgb_led_color(uint32_t color);
uint32_t app_get_ext_rgb_led_color(void);

#endif /* INC_APP_LED_H_ */
