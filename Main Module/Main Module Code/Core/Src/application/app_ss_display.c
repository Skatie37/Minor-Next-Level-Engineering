/*
 * app_ss_timer.c
 *
 *  Created on: 16 nov 2026
 *      Author: A_Wil
 */




#include <app_ss_display.h>
#include <main_module.h>
#include <general_settings.h>
#include <timer.h>
#include <SS_display.h>

extern Data_Structure_MainModule_TypeDef main_module_data;
extern Game_Data_TypeDef game_data;


/*!**********************************************************************************
 * @fn      void app_ss_display_update_ss_timer_do(void)
 *
 * @brief   Updates the countdown timer registers and refreshes the seven-segment display.
 *
 * @param   None
 *
 * @note    Must be called continuously inside the main loop (while(1)). Executes on every
 *          1 ms tick (T1MS flag) to decrement the minutes, seconds, and milliseconds in
 *          main_module_data when active, and updates the display buffer if display output
 *          is enabled. Stops decrementing once the timer reaches 00:00.000.
 *
 * @return  None
 ************************************************************************************/
void app_ss_display_update_ss_timer_do(void)
{
	uint8_t *app_data = (uint8_t*)&main_module_data;

	//extract timer active value from register
	uint8_t active = app_data[MM_SS_TIME_ACT_REG] & MM_SS_TIME_ACT_MASK;
	uint8_t minutes;
	uint8_t seconds;
	uint16_t milliseconds;


	//if timer is active
	if(timer_is_flag(T1MS))
	{
		/************************************************
		* UPDATE Seven segment display with timer data
		*************************************************/
		uint8_t display_active = app_data[MM_SS_TIME_DISPLAY_REG] & MM_SS_TIME_DISPLAY_MASK;

		if(display_active == MM_SS_TIME_DISPLAY_ACTIVE)
		{
			if(active == MM_SS_TIME_ACTIVE)
			{
				uint8_t m;
				uint8_t s;
				uint16_t ms;
				//get time left on the display
				app_ss_display_get_mm_timer(&m, &s, &ms);

				//if the timer has minutes left
				if(app_ss_display_get_mm_timer_status() == MM_TIMER_MINUTES)
				{
					uint16_t comb_time_m_s = ((uint16_t)m * 100) + s;
					//show mm:ss on the display
					app_ss_display_set_numbers(comb_time_m_s, 2);
				}
				//if the timer has seconds left
				else if(app_ss_display_get_mm_timer_status() == MM_TIMER_SECONDS)
				{
					//only display the highest 2 millisecond digits
					ms = ms /10;
					uint16_t comb_time_s_ms = ((uint16_t)s * 100) + ms;
					//show ss:msms on the display
					app_ss_display_set_numbers(comb_time_s_ms, 2);
				}
				//if the timer has milliseconds left
				else if(app_ss_display_get_mm_timer_status() == MM_TIMER_MILLISECONDS)
				{
					//only display the highest 2 millisecond digits
					ms = ms /10;
					uint16_t comb_time_s_ms = ((uint16_t)s * 100) + ms;
					//show msms on the display
					app_ss_display_set_numbers(comb_time_s_ms, 0);
				}
			}
		}


		/****************************************
		* UPDATE TIMER
		***************************************/
		if(active == MM_SS_TIME_ACTIVE)
		{
			//extract minutes from timer register
			minutes = app_data[MM_SS_TIME_M_REG];
			//extract seconds from timer register
			seconds = (app_data[MM_SS_TIME_S_REG] & MM_SS_TIME_S_MASK) >> 2;
			//extract milliseconds from timer register
			milliseconds = ((uint16_t)(app_data[MM_SS_TIME_MS_MSB_REG] & MM_SS_TIME_MS_MSB_MASK) << 8) | app_data[MM_SS_TIME_MS_LSB_REG];

			//increment timer
			if(milliseconds == 0 && seconds == 0 && minutes == 0)
			{
				//timer is 0
				return;
			}
			else if(milliseconds == 0 && seconds == 0)
			{
				minutes--;
				seconds = 59;
				milliseconds = 999;

				//store minutes in the register
				app_data[MM_SS_TIME_M_REG] = minutes;

				//store seconds and milliseconds msb in the register
				app_data[MM_SS_TIME_S_REG] = (seconds << 2) | (milliseconds >> 8);

				//store milliseconds lsb in the register
				app_data[MM_SS_TIME_MS_LSB_REG] = (uint8_t)milliseconds;

			}
			else if(milliseconds == 0)
			{
				seconds--;
				milliseconds = 999;

				//store seconds and milliseconds msb in the register
				app_data[MM_SS_TIME_S_REG] = (seconds << 2) | (milliseconds >> 8);

				//store milliseconds lsb in the register
				app_data[MM_SS_TIME_MS_LSB_REG] = (uint8_t)milliseconds;

			}
			else
			{
				milliseconds--;

				//store seconds and milliseconds msb in the register
				app_data[MM_SS_TIME_S_REG] = (app_data[MM_SS_TIME_S_REG] & MM_SS_TIME_S_MASK) | (milliseconds >> 8);

				//store milliseconds lsb in the register
				app_data[MM_SS_TIME_MS_LSB_REG] = (uint8_t)milliseconds;
			}
		}
	}
}

void app_ss_display_set_number(uint8_t number, uint8_t show_dot, uint8_t set_digit)
{
	SS_set_number(number, show_dot, set_digit);
}

void app_ss_display_set_numbers(uint16_t number, uint8_t show_dot)
{
	SS_set_numbers(number, show_dot, NOFILL);
}

void app_ss_display_set_start_time(uint8_t minutes, uint8_t seconds)
{
	//put time in start time register
	//put time in ss time register

	//guard seconds and minutes min not bigger then 8 bits, seconds not bigger then 59

	uint8_t *app_data = (uint8_t*)&main_module_data;

	//set start time minutes in register
	app_data[MM_START_TIME_M_REG] = minutes;
	app_data[MM_START_TIME_S_REG] = seconds;

	//set start time in the seven segment time display register
	app_data[MM_SS_TIME_M_REG] = minutes;
	app_data[MM_SS_TIME_S_REG] = seconds << 2;
	app_data[MM_SS_TIME_MS_LSB_REG] = 0;

}

//resets start time back to 0 minutes and 0 seconds
void app_ss_display_reset_start_time(void)
{
	app_ss_display_set_start_time(0, 0);
}


void app_ss_display_display_start_time(void)
{
	uint8_t *app_data = (uint8_t *)&main_module_data;

	uint8_t  start_m = app_data[MM_START_TIME_M_REG];
	uint8_t  start_s = app_data[MM_START_TIME_S_REG];
	uint16_t comb_start_time = 0;

	if (start_m == 0)
	{
		// Below 60s: display SS:00 (ms starts at 00)
		comb_start_time = (uint16_t)start_s * 100U;
	}
	else
	{
		// 60s or more: display MM:SS
		comb_start_time = ((uint16_t)start_m * 100U) + start_s;
	}

	app_ss_display_set_numbers(comb_start_time, 2);
}

//starts the timer
//requires app_update_timer_do(void) to be in main()
void app_ss_display_start_timer(void)
{
	uint8_t *app_data = (uint8_t*)&main_module_data;

	//set active timer bit
	app_data[MM_SS_TIME_ACT_REG] |= MM_SS_TIME_ACT_MASK;
}

//stops the timer
//requires app_update_timer_do(void) to be in main()
void app_ss_display_stop_timer(void)
{
	uint8_t *app_data = (uint8_t*)&main_module_data;

	//clear active timer bit
	app_data[MM_SS_TIME_ACT_REG] &= ~MM_SS_TIME_ACT_MASK;
}

void app_ss_display_show(void)
{
	uint8_t *app_data = (uint8_t*)&main_module_data;

	app_data[MM_SS_TIME_DISPLAY_REG] |= MM_SS_TIME_DISPLAY_ACTIVE;

	SS_set_display_enabled();
}

void app_ss_display_hide(void)
{
	uint8_t *app_data = (uint8_t*)&main_module_data;

	app_data[MM_SS_TIME_DISPLAY_REG] &= ~MM_SS_TIME_DISPLAY_ACTIVE;

	SS_set_display_disabled();
}

/*!**********************************************************************************
 * @fn      void app_ss_display_get_mm_timer(uint8_t *minutes, uint8_t *seconds, uint16_t *milliseconds)
 *
 * @brief   Reads the current countdown time from the Game Module's SS_TIME registers.
 *
 * @param[out] minutes       Pointer to store minutes (0..255), or NULL if unused.
 * @param[out] seconds       Pointer to store seconds (0..59), or NULL if unused.
 * @param[out] milliseconds  Pointer to store milliseconds (0..999), or NULL if unused.
 *
 * @return  None.
 ************************************************************************************/
void app_ss_display_get_mm_timer(uint8_t *minutes, uint8_t *seconds, uint16_t *milliseconds)
{
	uint8_t *app_data = (uint8_t *)&main_module_data;

	if (minutes != NULL)
	{
		*minutes = app_data[MM_SS_TIME_M_REG];
	}

	if (seconds != NULL)
	{
		*seconds = (app_data[MM_SS_TIME_S_REG] >> 2);
	}

	if (milliseconds != NULL)
	{
		*milliseconds = (uint16_t)app_data[MM_SS_TIME_MS_LSB_REG] |
				(((uint16_t)(app_data[MM_SS_TIME_S_REG] & MM_SS_TIME_MS_MSB_MASK)) << 8);
	}
}

uint8_t app_ss_display_get_mm_timer_status(void)
{
	uint8_t minutes = 0;
	uint8_t seconds = 0;
	uint16_t milliseconds = 0;

	app_ss_display_get_mm_timer(&minutes, &seconds, &milliseconds);

	if(minutes != 0)
	{
		return MM_TIMER_MINUTES;
	}
	if(minutes == 0 && seconds != 0)
	{
		return MM_TIMER_SECONDS;
	}
	else if(minutes == 0 && seconds == 0 && milliseconds != 0)
	{
		return MM_TIMER_MILLISECONDS;
	}
	//if the timer hits 0, return timer 0 status
	else if(minutes == 0 && seconds == 0 && milliseconds == 0)
	{
		return MM_TIMER_FINISHED;
	}
	else
	{
		return MM_TIMER_ERROR;
	}

}


void app_ss_display_reset_mm_display_buffer(void)
{
	SS_reset_display_buffer();
}
