/*
 * app_button_module.h
 *
 *  Created on: 27 okt 2026
 *      Author: A_Wil
 */

#ifndef INC_APP_GAME_MODULE_H_
#define INC_APP_GAME_MODULE_H_

#include <stdint.h>
#include <game_module.h>

#define GAME_INACTIVE								0
#define GAME_ACTIVE									1

#define APP_BUTTON_TOTAL_LEVELS						9
#define APP_RELEASE_EVENTS							7


#define APP_BTN_S_PRESS								0
#define APP_BTN_L_PRESS								1

#define APP_BLACK									0x000000
#define APP_WHITE									0xFFFFFF
#define APP_RED										0xFF0000
#define APP_GREEN									0x00FF00
#define APP_BLUE									0x0000FF
#define APP_YELLOW									0xFFFF00
#define APP_PURPLE									0x9000F0

//Seven segment display digits
#define APP_SS_0									0
#define APP_SS_1									1
#define APP_SS_2									2
#define APP_SS_3									3
#define APP_SS_4									4
#define APP_SS_5									5
#define APP_SS_6									6
#define APP_SS_7									7
#define APP_SS_8									8
#define APP_SS_9									9
#define APP_SS_EVEN									10
#define APP_SS_ODD									11




typedef enum
{
	APP_BUTTON_GAMESTATE_POWERUP					= 0,
	APP_BUTTON_GAMESTATE_INIT,
	APP_BUTTON_GAMESTATE_GAMELOOP,
	APP_BUTTON_GAMESTATE_STRIKE,
	APP_BUTTON_GAMESTATE_COMPLETED

}app_btn_state_Enum;


/*
 * struct that stores all the level game data, including:
 * - required button press, long- or shortpress
 * - color of the button
 * - color of the ledstrip
 * - mode of the led (led is blinking or a constant color ect..)
 * - mode of the ledstrip (ledstrip is blinking or a constant color ect..)
 */

typedef struct
{
	// short button press = 0, long button press = 1
	uint8_t btn_press_dur;

	// color of the button
	uint32_t btnled_color;

	// external RGB led color (present on the main module)
	uint32_t ext_rgb_led_color;

	// color of the ledstrip
	uint32_t ledstrip_color;

//	// ledstrip mode (constant, blinking, fading ect..)
//	uint8_t ledstrip_mode;

//	// button led mode (constant, blinking, fading ect..)
//	uint8_t btnled_mode;

	//external seven segment display digits (present on the main module)
	uint8_t ext_ss_digits;

}button_level_TypeDef;

typedef struct
{
	uint32_t strip_color;
	//required action to perform upon releasing the button
	uint8_t release_action;
} release_action_TypeDef;

typedef struct
{
	uint8_t button_level;

	const button_level_TypeDef *pcurrent_level;

	const release_action_TypeDef *pcurrent_release_action;

	// 1 when the game is finished
	uint8_t is_finished;

}buttnn_gamedata_TypeDef;



/************************************************
 * GLOBAL FUNCTION DEFINES
 ************************************************/
GAME_State_t app_gameloop(void);
void app_gameloop_reset(void);

#endif /* INC_APP_GAME_MODULE_H_ */
