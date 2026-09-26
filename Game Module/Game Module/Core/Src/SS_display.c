/*
 * shift_register.c
 *
 *  Created on: 24 sep 2026
 *      Author: A_Wil
 */


#include <SS_display.h>

extern SPI_HandleTypeDef hspi1;

volatile uint8_t current_digit 		= 0;
volatile uint8_t display_buffer[4]	= {0xFF, 0xFF, 0xFF, 0xFF};
volatile bool display_dots[4]		= {false, false, false, false};


uint8_t NUMBER_MAP[10] =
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
};


//TODO ADD AN EMPTY OPTION
void SS_set_number(uint8_t number, bool show_dot, uint8_t set_digit)
{
    // Check voor correcte invoer (0 t/m 3 voor de 4 cijfers)
    if(number > 9 || set_digit > 3)
        return;

    // Sla de data op in de globale buffers
    display_buffer[set_digit] = NUMBER_MAP[number];
    display_dots[set_digit]   = show_dot;
}

void SS_set_numbers(uint16_t number, uint8_t show_dot)
{
	if(number > 9999)
		return;

	uint8_t dot1 = 0, dot2 = 0, dot3 = 0, dot4 = 0;

	switch (show_dot)
	{
	case 0: dot1 = 1; break;
	case 1: dot2 = 1; break;
	case 2: dot3 = 1; break;
	case 3: dot4 = 1; break;
	}


	SS_set_number(number / 1000, 			dot1, 0);
	SS_set_number((number % 1000) / 100, 	dot2, 1);
	SS_set_number((number % 100) / 10, 		dot3, 2);
	SS_set_number(number % 10, 				dot4, 3);
}



void HAL_SPI_TxCpltCallback(SPI_HandleTypeDef *hspi)
{
    if (hspi->Instance == SS_SPI)
    {
        // 1. DATA LATCHEN: Schiet de data naar de uitgangen van de 74HC595
        HAL_GPIO_WritePin(SR_LATCH_GPIO_Port, SR_LATCH_Pin, GPIO_PIN_SET);

        // 2. TRANSISTOR AAN: Schakel nu pas het juiste cijfer in (RESET = AAN)
        switch(current_digit + 1)
        {
            case 1: HAL_GPIO_WritePin(SR_CA1_GPIO_Port, SR_CA1_Pin, GPIO_PIN_RESET); break;
            case 2: HAL_GPIO_WritePin(SR_CA2_GPIO_Port, SR_CA2_Pin, GPIO_PIN_RESET); break;
            case 3: HAL_GPIO_WritePin(SR_CA3_GPIO_Port, SR_CA3_Pin, GPIO_PIN_RESET); break;
            case 4: HAL_GPIO_WritePin(SR_CA4_GPIO_Port, SR_CA4_Pin, GPIO_PIN_RESET); break;
        }

        // 3. Volgende cijfer voor de volgende timer-tick
        current_digit = (current_digit + 1) % 4;
    }
}


void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == SS_TIM)
    {
        // 1. GHOSTING VOORKOMEN: Zet direct alle 4 de transistoren UIT (SET = UIT)
        HAL_GPIO_WritePin(SR_CA1_GPIO_Port, SR_CA1_Pin | SR_CA2_Pin | SR_CA3_Pin | SR_CA4_Pin, GPIO_PIN_SET);

        // 2. Bereid de byte voor (inclusief eventuele punt)
        // Static zorgt ervoor dat deze variabele in het RAM blijft bestaan voor de DMA!
        static uint8_t spi_data;
        spi_data = display_buffer[current_digit];

        if (display_dots[current_digit] == true)
            spi_data &= DOT;

        // 3. OPEN HET SCHUIFREGISTER: Latch laag
        HAL_GPIO_WritePin(SR_LATCH_GPIO_Port, SR_LATCH_Pin, GPIO_PIN_RESET);

        // Start DMA (De rest gebeurt in de TxCpltCallback hieronder!)
        HAL_SPI_Transmit_DMA(&hspi1, &spi_data, 1);

    }
}

