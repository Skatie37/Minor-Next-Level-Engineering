/*
 * app_ss_timer.c
 *
 *  Created on: 16 nov 2026
 *      Author: A_Wil
 */



#include <mm_register.h>
#include <app_ss_display.h>
#include <main_module.h>
#include <general_settings.h>
#include <timer.h>
#include <SS_display.h>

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
	if (mm_reg_get_ss_time_status_active() != MM_SS_TIME_STATUS_ACTIVE)
		return;

	if (timer_is_flag(T1MS))
	{
		timer_t ss_time = mm_reg_get_ss_time();

		/************************************************
		 * UPDATE Seven segment display with timer data
		 *************************************************/
		if (mm_reg_get_ss_time_status_display() != 0)
		{
			if (app_ss_display_get_mm_timer_status() == MM_TIMER_MINUTES)
			{
				uint16_t comb_time_m_s = ((uint16_t)ss_time.minutes * 100) + ss_time.seconds;
				// show mm:ss on the display
				app_ss_display_set_numbers(comb_time_m_s, 2);
			}
			else if (app_ss_display_get_mm_timer_status() == MM_TIMER_SECONDS)
			{
				uint8_t  ms_two_digits  = (uint8_t)(ss_time.milliseconds / 10);
				uint16_t comb_time_s_ms = ((uint16_t)ss_time.seconds * 100) + ms_two_digits;
				// show ss:msms on the display
				app_ss_display_set_numbers(comb_time_s_ms, 2);
			}
			else if (app_ss_display_get_mm_timer_status() == MM_TIMER_MILLISECONDS)
			{
				uint8_t  ms_two_digits  = (uint8_t)(ss_time.milliseconds / 10);
				uint16_t comb_time_s_ms = ((uint16_t)ss_time.seconds * 100) + ms_two_digits;
				// show msms on the display
				app_ss_display_set_numbers(comb_time_s_ms, 0);
			}
		}

		/****************************************
		 * UPDATE TIMER
		 ***************************************/
		if (ss_time.milliseconds == 0 && ss_time.seconds == 0 && ss_time.minutes == 0)
		{
			// timer is 0
			return;
		}
		else if (ss_time.milliseconds == 0 && ss_time.seconds == 0)
		{
			ss_time.minutes--;
			ss_time.seconds      = 59;
			ss_time.milliseconds = 999;
		}
		else if (ss_time.milliseconds == 0)
		{
			ss_time.seconds--;
			ss_time.milliseconds = 999;
		}
		else
		{
			ss_time.milliseconds--;
		}

		// store updated time in registers
		mm_reg_set_ss_time(ss_time);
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

//resets start time back to 0 minutes and 0 seconds
void app_ss_display_reset_start_time(void)
{
	mm_reg_reset_start_time();
	mm_reg_reset_ss_time();
}

void app_ss_display_display_start_time(void)
{
	timer_t  start_time      = mm_reg_get_start_time();
	uint16_t comb_start_time = 0;

	if (start_time.minutes == 0)
	{
		// Below 60s: display SS:00 (ms starts at 00)
		comb_start_time = (uint16_t)start_time.seconds * 100;
	}
	else
	{
		// 60s or more: display MM:SS
		comb_start_time = ((uint16_t)start_time.minutes * 100) + start_time.seconds;
	}

	app_ss_display_set_numbers(comb_start_time, 2);
}

//starts the timer
//requires app_update_timer_do(void) to be in main()
void app_ss_display_start_timer(void)
{
	mm_reg_set_ss_time_status_active(1);
}

//stops the timer
//requires app_update_timer_do(void) to be in main()
void app_ss_display_stop_timer(void)
{
	mm_reg_set_ss_time_status_active(0);
}

void app_ss_display_show(void)
{
	mm_reg_set_ss_time_status_display(1);

	SS_set_display_enabled();
}

void app_ss_display_hide(void)
{
	mm_reg_set_ss_time_status_display(0);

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
	timer_t ss_time = mm_reg_get_ss_time();

	if (minutes != NULL)
	{
		*minutes = ss_time.minutes;
	}

	if (seconds != NULL)
	{
		*seconds = ss_time.seconds;
	}

	if (milliseconds != NULL)
	{
		*milliseconds = ss_time.milliseconds;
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
