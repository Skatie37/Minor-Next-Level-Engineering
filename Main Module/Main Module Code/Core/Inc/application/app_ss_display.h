/*
 * app_ss_timer.h
 *
 *  Created on: 16 nov 2026
 *      Author: A_Wil
 */

#ifndef INC_APPLICATION_APP_SS_DISPLAY_H_
#define INC_APPLICATION_APP_SS_DISPLAY_H_

#include <stdint.h>


/*****************************************
 * TIMER DEFINES
 ****************************************/
#define MM_TIMER_FINISHED					0
#define MM_TIMER_MILLISECONDS				1
#define MM_TIMER_SECONDS					2
#define MM_TIMER_MINUTES					3
#define MM_TIMER_ERROR						4



void app_ss_display_update_ss_timer_do(void);
void app_ss_display_set_number(uint8_t number, uint8_t show_dot, uint8_t set_digit);
void app_ss_display_set_numbers(uint16_t number, uint8_t show_dot);
void app_ss_display_set_start_time(uint8_t minutes, uint8_t seconds);
void app_ss_display_reset_start_time(void);


/*!**********************************************************************************
 * @fn      void app_ss_display_display_start_time(void)
 *
 * @brief   Reads the Main Module's configured start time (MM:SS) and displays it
 *          on the seven-segment display with the colon/decimal separator enabled.
 *
 * @return  None.
 ************************************************************************************/
void app_ss_display_display_start_time(void);
void app_ss_display_start_timer(void);
void app_ss_display_stop_timer(void);
void app_ss_display_show(void);
void app_ss_display_hide(void);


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
void app_ss_display_get_mm_timer(uint8_t *minutes, uint8_t *seconds, uint16_t *milliseconds);

/*!**********************************************************************************
 * @fn      uint8_t app_ss_display_get_mm_timer_status(void)
 *
 * @brief   Checks the remaining Game Module timer values and returns the highest
 *          active time unit or finished status.
 *
 * @return  uint8_t  Timer status code:
 *                   - GM_TIMER_MINUTES:      Minutes remaining.
 *                   - GM_TIMER_SECONDS:      Only seconds/ms remaining.
 *                   - GM_TIMER_MILLISECONDS: Only milliseconds remaining.
 *                   - GM_TIMER_FINISHED:     Timer reached 00:00:000.
 *                   - GM_TIMER_ERROR:        Error state.
 ************************************************************************************/
uint8_t app_ss_display_get_mm_timer_status(void);

void app_ss_display_reset_mm_display_buffer(void);

#endif /* INC_APPLICATION_APP_SS_DISPLAY_H_ */
