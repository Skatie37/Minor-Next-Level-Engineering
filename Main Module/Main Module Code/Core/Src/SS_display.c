/*
 * shift_register.c
 *
 *  Created on: 24 sep 2026
 *      Author: A_Wil
 */


#include "string.h"
#include <SS_display.h>

extern SPI_HandleTypeDef hspi1;

volatile uint8_t current_digit 						= 0;
volatile uint8_t display_status 					= DISPLAY_DISABLED;
uint8_t display_buffer[2][DISPLAY_SIZE]				=	{{0xFF, 0xFF, 0xFF, 0xFF},
														 {0xFF, 0xFF, 0xFF, 0xFF}};
bool display_dots[DISPLAY_SIZE]						= {NULL};


uint8_t NUMBER_MAP[11] =
{
		[0] = NUMBER_0,
		[1] = NUMBER_1,
		[2] = NUMBER_2,
		[3] = NUMBER_3,
		[4] = NUMBER_4,
		[5] = NUMBER_5,
		[6] = NUMBER_6,
		[7] = NUMBER_7,
		[8] = NUMBER_8,
		[9] = NUMBER_9,
		[10] = EMPTY
};


void SS_set_number(uint8_t number, uint8_t dot, uint8_t digit)
{
    // Check voor correcte invoer (0 t/m 3 voor de 4 cijfers)
    if(number > 10 || digit > 3)
    {
    	return;
    }

	// Store data in the global buffer
	display_buffer[DISPLAY_ENABLED][digit] = NUMBER_MAP[number];
	display_dots[digit]   = dot;
}


void SS_set_numbers(uint16_t number, uint8_t dot_pos, uint8_t fill_empty_space)
{
    if (number > 9999)
        number = 9999;

    // split number into separate digits
    uint8_t digits[DISPLAY_SIZE];
    digits[0] = number / 1000;
    digits[1] = (number / 100) % 10;
    digits[2] = (number / 10) % 10;
    digits[3] = number % 10;

    // Loop through all 4 digits from left (0) to right (3)
    for (uint8_t i = 0; i < DISPLAY_SIZE; i++)
    {
        // Skip leading zeros if fill_empty_space is 0
        if (!fill_empty_space && i < 3)
        {
            if ((i == 0 && number < 1000) || (i == 1 && number < 100)  || (i == 2 && number < 10))
            {
                digits[i] = 10;
            }
        }

        uint8_t has_dot = (dot_pos == (i + 1)) ? 1 : 0;

        SS_set_number(digits[i], has_dot, i);
    }
}


uint16_t SS_get_numbers(void)
{
    uint16_t result = 0;

    for (uint8_t i = 0; i < DISPLAY_SIZE; i++)
    {
        // Set bit 7 (0x80) to 1 so an active decimal point (bit 7 = 0)
        // doesn't prevent matching your NUMBER_x defines
        uint8_t raw_digit = display_buffer[DISPLAY_ENABLED][i] | 0x80;
        uint8_t digit_val = 0;

        switch (raw_digit)
        {
            case NUMBER_0: digit_val = 0; break;
            case NUMBER_1: digit_val = 1; break;
            case NUMBER_2: digit_val = 2; break;
            case NUMBER_3: digit_val = 3; break;
            case NUMBER_4: digit_val = 4; break;
            case NUMBER_5: digit_val = 5; break;
            case NUMBER_6: digit_val = 6; break;
            case NUMBER_7: digit_val = 7; break;
            case NUMBER_8: digit_val = 8; break;
            case NUMBER_9: digit_val = 9; break;
            case EMPTY:    digit_val = 0; break;
            default:       digit_val = 0; break;
        }

        // Shift existing digits left by one decimal place and add the new digit
        result = (result * 10) + digit_val;
    }

    return result;
}


void SS_set_display_enabled(void)
{
	display_status 	= DISPLAY_ENABLED;
}


void SS_set_display_disabled(void)
{
	display_status 	= DISPLAY_DISABLED;
}

void SS_reset_display_buffer(void)
{
	memset(&display_buffer, DISPLAY_DEFAULT, sizeof(display_buffer));
	memset(&display_dots, 0, sizeof(display_dots));
}


void HAL_SPI_TxCpltCallback(SPI_HandleTypeDef *hspi)
{
    if (hspi->Instance == SS_SPI)
    {
        // 1. DATA LATCHEN: Schiet de data naar de uitgangen van de 74HC595
        HAL_GPIO_WritePin(SS_RCLK_GPIO_Port, SS_RCLK_Pin, GPIO_PIN_SET);

        // 2. TRANSISTOR AAN: Schakel nu pas het juiste cijfer in (RESET = AAN)
        switch(current_digit + 1)
        {
            case 1: HAL_GPIO_WritePin(SS_CA1_GPIO_Port, SS_CA1_Pin, GPIO_PIN_RESET); break;
            case 2: HAL_GPIO_WritePin(SS_CA2_GPIO_Port, SS_CA2_Pin, GPIO_PIN_RESET); break;
            case 3: HAL_GPIO_WritePin(SS_CA3_GPIO_Port, SS_CA3_Pin, GPIO_PIN_RESET); break;
            case 4: HAL_GPIO_WritePin(SS_CA4_GPIO_Port, SS_CA4_Pin, GPIO_PIN_RESET); break;
        }

        // 3. Volgende cijfer voor de volgende timer-tick
        current_digit = (current_digit + 1) % 4;
    }
}



//TODO this timer should be set to 1000hz to correctly display the ms on the display1
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == SS_TIM)
    {
        // 1. GHOSTING VOORKOMEN: Zet direct alle 4 de transistoren UIT (SET = UIT)
        HAL_GPIO_WritePin(SS_CA1_GPIO_Port, SS_CA1_Pin | SS_CA2_Pin | SS_CA3_Pin | SS_CA4_Pin, GPIO_PIN_SET);

        // 2. Bereid de byte voor (inclusief eventuele punt)
        // Static zorgt ervoor dat deze variabele in het RAM blijft bestaan voor de DMA!
        static uint8_t spi_data;


        if(display_status == DISPLAY_ENABLED)
        {
        	spi_data = display_buffer[DISPLAY_ENABLED][current_digit];

        	if (display_dots[current_digit] == true)
        		spi_data &= DOT;
        }
        else if(display_status == DISPLAY_DISABLED)
        	spi_data = display_buffer[DISPLAY_DISABLED][current_digit];


        // 3. OPEN HET SCHUIFREGISTER: Latch laag
        HAL_GPIO_WritePin(SS_RCLK_GPIO_Port, SS_RCLK_Pin, GPIO_PIN_RESET);

        // Start DMA (De rest gebeurt in de TxCpltCallback hieronder!)
        HAL_SPI_Transmit_DMA(&hspi1, &spi_data, 1);

    }
}

