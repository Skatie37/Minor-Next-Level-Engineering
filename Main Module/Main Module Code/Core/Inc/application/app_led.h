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
uint32_t app_get_ext_rgb_led_color(void);

/*!**********************************************************************************
 * @fn      void app_set_gm_ext_rgb_led(uint8_t dev_addr)
 *
 * @brief   Transmits the Main Module's EXTERNAL_RGB_LED register data via I2C
 *          to a single Game Module.
 *
 * @param[in] dev_addr  I2C device address of the target Game Module (0x11 to 0x1B).
 *
 * @return  None.
 ************************************************************************************/
void app_set_gm_ext_rgb_led(uint8_t dev_addr);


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
void app_mm_reset_ext_rgb_led(void);

#endif /* INC_APP_LED_H_ */
