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

void app_set_mm_ext_rgb_led_color(uint32_t color);

/*!**********************************************************************************
 * @fn      void app_set_gm_ext_rgb_led_play(void)
 *
 * @brief   Iterates through all game module slots and sends the Main Module's
 *          EXTERNAL_RGB_LED configuration to each active module selected for the
 *          current level.
 *
 * @return  None.
 ************************************************************************************/
void app_set_gm_ext_rgb_led_play(void);


void app_set_mm_ext_rgb_led_random_play(void);

#endif /* INC_APP_LED_H_ */
