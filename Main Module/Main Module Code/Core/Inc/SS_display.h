/*
 * shift_register.h
 *
 *  Created on: 24 sep 2026
 *      Author: A_Wil
 */

#ifndef INC_SS_DISPLAY_H_
#define INC_SS_DISPLAY_H_

#include <main.h>
#include <stdbool.h>



//settings
#define SS_SPI											SPI1
#define SS_TIM											TIM3

#define	DISPLAY_SIZE									4				//amount of digits on the display
#define DISPLAY_DEFAULT									0xff			//default value (no segment displayed)

#define NUMBER_0										0xC0
#define NUMBER_1										0xF9
#define NUMBER_2										0xA4
#define NUMBER_3										0xB0
#define NUMBER_4										0x99
#define NUMBER_5										0x92
#define NUMBER_6										0x82
#define NUMBER_7										0xF8
#define NUMBER_8										0x80
#define NUMBER_9										0x90
#define EMPTY											0xFF
#define DOT												0x7F

#define DISPLAY_DISABLED								0x00
#define DISPLAY_ENABLED									0x01

#define NOFILL											0x00
#define FILL											0x01


/*!**********************************************************************************
 * @fn      void SS_set_number(uint8_t number, uint8_t dot, uint8_t digit)
 *
 * @brief   Sets a single digit and its decimal point state in the display buffer.
 *
 * @param   number   The digit to display (0–9, or 10 to leave the digit blank).
 * @param   dot		 Decimal point state for this digit (0 = off, non-zero = on).
 * @param   digit    Target digit index from left to right (0 to 3).
 *
 * @note    Inputs outside the valid range (number > 10 or digit > 3) are ignored.
 *          Updates the active display buffer and dot array directly.
 *
 * @return  None
 ************************************************************************************/
void SS_set_number(uint8_t number, uint8_t dot, uint8_t digit);


/*!**********************************************************************************
 * @fn      void SS_set_numbers(uint16_t number, uint8_t dot_pos, uint8_t fill_empty_space)
 *
 * @brief   Displays a 4-digit number on the seven-segment display.
 *
 * @param   number            The value to display (0 to 9999; clamped to 9999 if higher).
 * @param   dot_pos           Decimal point position (0 = none, 1–4 = digit from left to right).
 * @param   fill_empty_space  Leading zero behavior (0 = blank leading spaces, 1 = pad with zeros).
 *
 * @note    This function updates the display buffer for all digits. Values will be shown
 *          once the display is enabled, even if currently disabled via SS_set_display_disabled().
 *
 * @return  None
 ************************************************************************************/
void SS_set_numbers(uint16_t number, uint8_t dot_pos, uint8_t fill_empty_space);


/*!**********************************************************************************
 * @fn		uint16_t SS_get_numbers(void)
 *
 * @brief	function that returns the numbers on the seven segment display.
 *
 * @note	This function returns the numbers that would be displayed on the
 * 			seven segment display. Even if the display has been disabled by calling the
 * 			SS_set_display_disabled() function.
 *
 * @return 	Seven segment display number as uin16_t
 *
 ************************************************************************************/
uint16_t SS_get_numbers(void);


/*!**********************************************************************************
 * @fn		void SS_set_display_enabled(void)
 *
 * @brief	Enables the seven segment display.
 *
 * @param	None
 *
 * @note	Calling this function swaps the global "display_buffer" to its second
 * 			element, so that no segments are lit up.
 *
 * @return 	None
 *
 ************************************************************************************/
void SS_set_display_enabled(void);


/*!**********************************************************************************
 * @fn		void SS_set_display_disabled(void)
 *
 * @brief	Disables the seven segment display.
 *
 * @param	None
 *
 * @note	Calling this function swaps the global "display_buffer" to its second
 * 			element, so that no segments are lit up.
 * 			The timer used to send SPI data to the shift register is not stopped.
 *
 * @return 	None
 *
 ************************************************************************************/
void SS_set_display_disabled(void);

void SS_reset_display_buffer(void);

#endif /* INC_SS_DISPLAY_H_ */
