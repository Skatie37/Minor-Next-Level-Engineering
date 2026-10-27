/*
 * button.c
 *
 *  Created on: 13 sep 2026
 *      Author: A_Wil
 */

#include <button.h>
#include <stddef.h>

static BTN_HandleTypeDef* pbuttonhandler[MAX_BUTTONS];
static uint8_t button_count = 0;

void button_do(void)
{
	uint32_t current_tick = HAL_GetTick();

	for(uint8_t i = 0; i < button_count; i++)
	{
		BTN_HandleTypeDef *btn = pbuttonhandler[i];

		if(btn->event == BTN_EVT_SET && btn->state == BTN_IDLE_STATE)
		{
			if(current_tick - btn->dbs_last_tick >= DEBOUNCE_MS)
			{
				btn->state = BTN_PRESSED;
				btn->press_last_tick = current_tick;
			}
		}

		else if(btn->event == BTN_EVT_RESET)
		{
			//debounce the release event
			if(current_tick - btn->dbr_last_tick >= DEBOUNCE_MS)
			{
				if(btn->state == BTN_PRESSED)
				{
					btn->state = BTN_SHORT_PRESS;
				}
				else if (btn->state == BTN_SHORT_PRESS &&
						current_tick - btn->timeout_last_tick >= TIMEOUT_MS)
				{
					btn->state = BTN_IDLE_STATE;
					btn->is_reading = false;
				}
				//if the button is released after a long press
				else if(btn->state == BTN_LONG_PRESS)
				{
					btn->state = BTN_LONG_RELEASED;
				}
				else if(btn->state == BTN_LONG_RELEASED &&
						current_tick - btn->timeout_last_tick >= TIMEOUT_MS)
				{
					btn->state = BTN_IDLE_STATE;
					btn->is_reading = false;
				}

			}
		}
		else if (btn->state == BTN_PRESSED && (current_tick - btn->press_last_tick >= LONG_PRESS_MS))
		{
			btn->state = BTN_LONG_PRESS;
			btn->is_reading = false;

		}

	}

}

uint8_t button_init(BTN_HandleTypeDef *hbtn, GPIO_TypeDef *GPIO_Port, uint16_t GPIO_Pin)
{
	//check if the handler is empty or if the button limit has been reached.
	if(hbtn == NULL || button_count >= MAX_BUTTONS)
		return ERROR;

	hbtn->event					= BTN_EVT_RESET;
	hbtn->state					= BTN_IDLE_STATE;
	hbtn->GPIO_Port				= GPIO_Port;
	hbtn->GPIO_Pin				= GPIO_Pin;
	hbtn->dbs_last_tick			= 0;
	hbtn->dbr_last_tick			= 0;
	hbtn->timeout_last_tick		= 0;
	hbtn->is_reading			= false;

	//save the adress of the handler
	pbuttonhandler[button_count] = hbtn;
	button_count++;

	return SUCCESS;
}



BTN_State_t button_get_state(BTN_HandleTypeDef *hbtn)
{
	//check if a button is initialized.
	if(hbtn == NULL) return false;

	BTN_State_t state = hbtn->state;

//	if() //dont reset event if its pressed or released
	//reset button flag upon reading

	switch(state)
	{
	case BTN_IDLE_STATE:

		if(hbtn->event == BTN_EVT_RESET)
			hbtn->is_reading = false;
		break;

	case BTN_SHORT_PRESS:

		hbtn->state = BTN_IDLE_STATE;
		break;

	case BTN_LONG_PRESS:

	case BTN_PRESSED:

		if(hbtn->is_reading == false)
		{
			hbtn->is_reading = true;
			return state;
		}
		else
			return BTN_IDLE_STATE;

	default:
	}

	//return button flag
	return state;
}



#ifndef EXTI_CALLBACK


void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{

	/********************************************
	 * BUTTON CALLBACK
	 ********************************************/
    // Check what button the interrupt came from
	for(uint8_t i = 0; i < button_count; i++)
	{
		BTN_HandleTypeDef *btn = pbuttonhandler[i];

		if (btn->GPIO_Pin == GPIO_Pin)
		{
			GPIO_PinState btn_state = HAL_GPIO_ReadPin(btn->GPIO_Port, btn->GPIO_Pin);
			uint32_t current_tick = HAL_GetTick();

			//button is pressed (active low)
			if(btn_state == GPIO_PIN_RESET)
			{
				btn->event = BTN_EVT_SET;
				btn->dbs_last_tick = current_tick;
			}
			//button is released
			else
			{
				btn->event = BTN_EVT_RESET;
				btn->dbr_last_tick = current_tick;
				btn->timeout_last_tick = current_tick;
			}


			break;
		}
	}
}

#endif
