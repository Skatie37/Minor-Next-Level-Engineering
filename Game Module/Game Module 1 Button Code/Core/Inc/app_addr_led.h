/*
 * app_addr_led.h
 *
 *  Created on: 12 nov 2026
 *      Author: A_Wil
 */

#ifndef INC_APP_ADDR_LED_H_
#define INC_APP_ADDR_LED_H_


#include <addr_led.h>



#define BUTTON_LED_COUNT								8
#define STRIP_LED_COUNT									8

#define BUTTON_BRIGHTNESS								50
#define STRIP_BRIGHTNESS								50


void app_addr_led_set_button_color_white(void);
void app_addr_led_set_button_color_black(void);
void app_addr_led_set_button_color_red(void);
void app_addr_led_set_button_color_green(void);
void app_addr_led_set_button_color_blue(void);
void app_addr_led_set_button_color_yellow(void);
void app_addr_led_set_button_color_purple(void);
void app_addr_led_set_button_color_violet(void);
void app_addr_led_set_button_color_cyan(void);


void app_addr_led_set_strip_color(uint32_t color);
void app_addr_led_set_strip_color_white(void);
void app_addr_led_set_strip_color_black(void);
void app_addr_led_set_strip_color_red(void);
void app_addr_led_set_strip_color_green(void);
void app_addr_led_set_strip_color_blue(void);
void app_addr_led_set_strip_color_yellow(void);
void app_addr_led_set_strip_color_purple(void);
void app_addr_led_set_strip_color_violet(void);
void app_addr_led_set_strip_color_cyan(void);



#endif /* INC_APP_ADDR_LED_H_ */
