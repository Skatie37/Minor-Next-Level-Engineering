
/**
 * @file timer.c
 * @authors A Willigenburg
 * @date 13-9-2026
 * @brief File contains functions to control the timers
 */

#include "timer.h"
#include <stdbool.h>

/* timer flag values */
static uint32_t local_ticks;
static uint8_t local_flags;
static uint8_t flags;
static uint8_t mils2;
static uint8_t mils10;
static uint8_t mils20;
static uint8_t secs;
static uint8_t mins;

/*!**********************************************************************************
 * @fn		void timer_init (void)
 *
 * @brief	Initialize systimer.
 *
 * @note	HAL Systick should be set to 1KHz (default)
 * 			If it is not set to 1KHz, do so by using HAL_SetTickFreq(HAL_TICK_FREQ_1KHZ);
 *
 * @return 	NULL
 *
 ************************************************************************************/
void timer_init (void)
{
	/* initialize timers flags variable */
	local_ticks	= 0;													// local copy of counter
	local_flags = T2MS;													// local 2ms mark
	mils2		= 5;													// preset 10ms prescaler (@2ms)
	mils10		= 2;													// preset 20ms prescaler (@10ms)
	mils20		= 5;													// preset 100ms prescaler (@20ms)
	secs		= 10;													// preset 1sec prescaler (@100ms)
	mins		= 60;													// preset minutes prescaler (@1s)
}

/*!**********************************************************************************
 * @fn		void systimer_do (void)
 *
 * @brief	Timer handling.
 *
 * @return 	NULL
 *
 ************************************************************************************/
void timer_do (void)
{
	static uint32_t prev = 0;
	uint32_t now = HAL_GetTick();
	uint32_t diff = now - prev;

	prev = now;
	local_ticks += diff;

	flags &= ~(T1MS | T2MS | T10MS | T20MS | T100MS | T1S | T1M);						// Reset timer flag

	while (local_ticks > 0)
	{

		// --- 1ms TIMER ---
		local_ticks--;
		flags |= T1MS;

		// --- 2ms TIMER ---
		local_flags ^= T2MS;
		if ((local_flags & T2MS) == 0) continue;
		flags |= T2MS;

		// --- 10ms TIMER ---
		if (--mils2 > 0) continue;
		mils2 = 5;
		flags |= T10MS;

		// --- 20ms TIMER ---
		if (--mils10 > 0) continue;
		mils10 = 2;
		flags |= T20MS;

		// --- 100ms TIMER ---
		if (--mils20 > 0) continue;
		mils20 = 5;
		flags |= T100MS;

		// --- 1 SECOND TIMER ---
		if (--secs > 0) continue;
		secs = 10;
		flags |= T1S;

		// --- 1 MINUTE TIMER ---
		if (--mins > 0) continue;
		mins = 60;
		flags |= T1M;
	}
}


/*!**********************************************************************************
 * @fn		inline bool timer_is_flag (uint8_t tflag)
 *
 * @brief	Check if timer flag is set.
 *
 * @param	tflag: timer flag to check (T1MS, T2MS, T10MS, T20MS, 100MS, T1S or T1M)
 *
 * @return 	TRUE = flag set; FALSE = flag not set
 *
 ************************************************************************************/
bool timer_is_flag (uint8_t tflag)
{
	return ((flags & tflag) ? true : false);
}
