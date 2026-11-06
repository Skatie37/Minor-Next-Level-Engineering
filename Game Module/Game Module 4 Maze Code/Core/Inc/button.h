/*
 * button.h
 *
 *  Created on: 13 sep 2026
 *      Author: A_Wil
 */

#ifndef INC_BUTTON_H_
#define INC_BUTTON_H_

#include "main.h"
#include "stdbool.h"

/******************************************************************************
 SETTINGS
 *****************************************************************************/

#define DEBOUNCE_MS						50//debounce timer in ms
#define LONG_PRESS_MS					500										//duration of a long press in ms
#define TIMEOUT_MS						50										//timeout timer in ms

/******************************************************************************
 DEFINES
 *****************************************************************************/
#define MAX_BUTTONS						4										//Amount of buttons used

typedef enum
{
	BTN_EVT_RESET			= 0,
	BTN_EVT_SET,
}BTN_Event_t;

// Button state after the debounce
typedef enum
{
	BTN_IDLE_STATE			= 0,
	BTN_SHORT_PRESS,
	BTN_LONG_PRESS,
	BTN_PRESSED,
	BTN_LONG_RELEASED,												//button is released after LONG_PRESS_MS
}BTN_State_t;

typedef struct
{
	BTN_Event_t		event;
	BTN_State_t		state;
	GPIO_TypeDef	*GPIO_Port;
	uint16_t		GPIO_Pin;
	uint32_t		dbs_last_tick;									//debiounce set timer
	uint32_t		dbr_last_tick;									//redounce reset timer
	uint32_t		press_last_tick;
	uint32_t		timeout_last_tick;
	bool			is_reading;										//currently reading button = true, not reading button = false
}BTN_HandleTypeDef;


//TODO
/*!**********************************************************************************
 * @fn		void button_do(void);
 *
 * @brief
 *
 * @return 	NULL
 *
 ************************************************************************************/
void button_do(void);

//TODO
/*!**********************************************************************************
 * @fn		void button_init(BTN_HandleTypeDef *hbtn, uint16_t GPIO_Pin);
 *
 * @brief
 *
 * @return 	NULL
 *
 ************************************************************************************/
uint8_t button_init(BTN_HandleTypeDef *hbtn, GPIO_TypeDef *GPIO_Port, uint16_t GPIO_Pin);


//TODO
/*!**********************************************************************************
 * @fn		button_get_state(BTN_HandleTypeDef *hbtn);
 *
 * @brief
 *
 * @return 	NULL
 *
 ************************************************************************************/
BTN_State_t button_get_state(BTN_HandleTypeDef *hbtn);

#endif /* INC_BUTTON_H_ */
