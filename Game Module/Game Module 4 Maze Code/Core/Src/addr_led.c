

/**
 * @file addr_led.c
 * @authors A Willigenburg
 * @date 03-03-2024
 * @brief File contains functions to control addressable LEDs
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <main.h>

#include "addr_led.h"
#include "timer.h"

extern SPI_HandleTypeDef hspi2;

/*!**********************************************************************************
 * @brief   Structure for initializing the leds.
 ************************************************************************************/
typedef struct
{
    uint32_t		RGB_value;				// The RGB_value is stored in here
	uint8_t			led;					// Led number
	uint32_t		color;					// Led color
	uint32_t		color_to;				// Led color to fade to
	uint16_t		time_fade;				// Duration of the fade
	uint16_t		time_passed;			// Time that has passed in ms
	uint8_t			brightness;				// The brightness value of the led
	e_ledmode_t		mode;					// Fade mode: IN, OUT, COLOR

    uint8_t			send_value[BITS_RGB];	// This array contains the RGB_value in sendable bits
} s_cRGB_t;

typedef struct
{
	bool new_rx_val;																				// Tracks if a new value is ready to be send
} s_transctrl_t;

/*!**********************************************************************************
 * @brief   Local Prototypes
 ************************************************************************************/
void		bit_swap					(uint8_t *temparr, uint32_t rgb_val);						// This function turns the RGB_value into usable bits to send to the leds
uint32_t 	RGB_to_GRB					(uint32_t rgb_val);
void		update_color				(uint8_t led, uint32_t color, uint8_t brightness);
void		update_all					(uint32_t color, uint8_t brightness);
void		transfer					(void);														// Function to send the spi_buf to all the leds
uint32_t 	adj_brightness				(uint32_t color, uint8_t brightness);
void		fade_out_do					(s_cRGB_t * addrledfade);
void		fade_in_do					(s_cRGB_t * addrledfade);
void		fade_color_do				(s_cRGB_t * addrledfade);
void		pulse_do					(s_cRGB_t * ledfade);

s_cRGB_t leds[TOTAL_LEDS];																			// a struct for all the leds
s_transctrl_t transctrl;

/*!**********************************************************************************
 * @fn		void addr_led_init(void)
 *
 * @brief	Initialize adressable LED
 *
 * @return 	NULL
 *
 ************************************************************************************/
void addr_led_init(void)
{
	for(uint8_t i = 0; i < TOTAL_LEDS; i++)
		memset(&leds[i], 0, sizeof(leds[i]));

//	spi_init (MOSI, SPI_PIN_NOT_USED, SCK, SPI_PIN_NOT_USED);										// Initialize SPI

	transctrl.new_rx_val = false;																	// new transmit value present (all leds to BLACK)

	//enable addressable led loadshift, and after a short relay the logic level shifter
	HAL_GPIO_TogglePin(ADDR_LED_LS_GPIO_Port, ADDR_LED_LS_Pin);
	HAL_Delay(50);
	HAL_GPIO_TogglePin(LLS__OE_GPIO_Port, LLS__OE_Pin);

	HAL_SPI_Transmit(&hspi2, 0b00000000, 1, 1);														//set SPI data line low

	addr_led_set_color_all(BLACK, 100);																// Initialize all leds off (BLACK)
}

/*!**********************************************************************************
 * @fn		void bit_swap(uint8_t *temparr, uint32_t rgb_val)
 *
 * @brief	Put the 24 bits RGB value into a 8 bits array
 *
 * @note	This function is called to split the RGB values into an array
 *
 * @param	temparr : pointer to an array to store logic "1" or "0" in bits
 * @param	rgb_val : rgb value that will be split
 *
 * @return 	NULL
 *
 ************************************************************************************/
void bit_swap(uint8_t *temparr, uint32_t rgb_val)
{
	for(uint8_t i = 0; i < BITS_RGB; i++)															// Cycle trough all the usefull bits, 24 bits in total
	{
		if ((rgb_val << i) & RGB_mask)																// Check all the bits from the MSB to LSB
			temparr[i] = LOGIC_ONE_SEND;															// If the check is equal to a "1", set a logic one inside the temparr
		else
			temparr[i] = LOGIC_ZERO_SEND;															// If the check is equal to a "0", set a logic zero inside the temparr
	}
}

/*!**********************************************************************************
 * @fn		uint32_t RGB_to_GRB(uint32_t rgb_val)
 *
 * @brief	Swap bits from a RGB value to a GRB value
 *
 * @note	This function will swap the Red and Green values with each other
 *
 * @param	rgb_val : RGB value that will be swapped to a GRB value
 *
 * @return 	The GRB value
 *
 ************************************************************************************/
uint32_t RGB_to_GRB(uint32_t rgb_val)
{
	int32_t R = (rgb_val >> 16) & 0xff;																// Store the red value in R
	int32_t G = (rgb_val >> 8) & 0xff;																// Store the green value in G
	int32_t B = rgb_val & 0xff;																		// Store the blue value in B
	uint32_t GRB = 0;																				// Reset GRB value to zero
	GRB = GRB | G;																					// Put the green value into the GRB value
	GRB = (GRB << 8) | R;																			// Put the red value into the GRB value
	GRB = (GRB << 8) | B;																			// Put the blue value into the GRB value
	return GRB;																						// Return the GRB value containing the RGB value in a GRB format (Red and Green values are swapped)
}

/*!**********************************************************************************
 * @fn		void addr_led_set_color(uint8_t led, uint32_t color, uint8_t brightness)
 *
 * @brief	Set color to one addressable led
 *
 * @note	The color set to the addressable led is stored in a structure type variable.
 * 			To display the color and brightness, use the update() function.
 *
 * @param	led : number of led, between 0 - TOTAL_LEDS
 * @param	rgb_val : a 24 bits value need to be given. This contains the RGB value to
 * 			set the led
 * @param	brightness : a value between 0 and 100 to set the brightness of the leds
 *			from 0% to 100%.
 *
 * @return 	NULL
 *
 ************************************************************************************/
void addr_led_set_color(uint8_t led, uint32_t color, uint8_t brightness)
{
	if((brightness == 0) || (color == BLACK))
		leds[led].mode = OFF;
	else
		leds[led].mode = ON;

	update_color(led, color, brightness);
}

/*!**********************************************************************************
 * @fn		void update_color(uint8_t led, uint32_t color, uint8_t brightness)
 *
 * @brief	Update color of one addressable led
 *
 * @note	The color set to the addressable led is stored in a structure type variable.
 * 			To display the color and brightness, use the addr_led_update() function.
 *
 * @param	led : number of led, between 0 - TOTAL_LEDS
 * @param	rgb_val : a 24 bits value need to be given. This contains the RGB value to
 * 			set the led
 * @param	brightness : a value between 0 and 100 to set the brightness of the leds
 *			from 0% to 100%.
 *
 * @return 	NULL
 *
 ************************************************************************************/
void update_color(uint8_t led, uint32_t color, uint8_t brightness)
{
	uint8_t temparr[BITS_RGB];																		// Array to store temporary values in
	uint32_t adjusted_color;																		// Variable for the color after adjusting the brightness

	if (led >= TOTAL_LEDS)																			// Led may not be higher then TOTAL_LEDS, that led would not exist
		led = TOTAL_LEDS-1;																			// Set led to the highest available led

	if (brightness > MAX_BRIGHTNESS)																// The brightness may not be higher then the max brightness
		brightness = MAX_BRIGHTNESS;																// Set the brightness to the maximum value.

	leds[led].RGB_value = color;																	// Store the color

	leds[led].brightness = brightness;																// Storing the brightness

	adjusted_color = adj_brightness(color, brightness);												// Adjust brightness of the LEDS

#ifdef USE_RGB_VALUE
	bit_swap(temparr, RGB_to_GRB(adjusted_color));													// This function is called to store the grb val inside a array called temparr
#else
	bit_swap(temparr, adjusted_color);																// This function is called to store the rgb_val inside a array called temparr
#endif	// USE_RGB_VALUE

	for (uint8_t temp_cnt = 0; temp_cnt < BITS_RGB; temp_cnt++)										// Set the send_value variable with all the temparr data
		leds[led].send_value[temp_cnt] = temparr[temp_cnt];

	transctrl.new_rx_val = true;																	// New data is ready to be send
}

/*!**********************************************************************************
 * @fn		void update_all(uint32_t color, uint8_t brightness)
 *
 * @brief	Set all addressable leds to a certain color
 *
 * @note	The colors update to the addressable leds is stored in a structure type
 * 			variables.
 * 			To display the leds color and brightness, use the update() function.
 *
 * @param	color : a 24 bits value need to be given. This contains the RGB value to
 * 			update the led.
 * @param	brightness : a value between 0 and 100 to set the brightness of the led
 *			from 0% to 100%.
 *
 * @return 	NULL
 *
 ************************************************************************************/
void update_all(uint32_t color, uint8_t brightness)
{
	uint8_t temparr[BITS_RGB];																		// Array to store temporary values in
	uint32_t adjusted_color;																		// Variable for the color after adjusting the brightness

	if (brightness > MAX_BRIGHTNESS)																// The brightness may not be higher then the max brightness
		brightness = MAX_BRIGHTNESS;																// Set the brightness to the maximum value.

	for (uint8_t i = 0; i < TOTAL_LEDS; i++)														// Store all the RGB_values inside the RGB_value of all the leds
	{
		leds[i].RGB_value = color;																	// Storing process
		leds[i].brightness = brightness;															// Storing process
	}

	adjusted_color = adj_brightness(color, brightness);												// Adjust brightness of the LEDS

#ifdef USE_RGB_VALUE
	bit_swap(temparr, RGB_to_GRB(adjusted_color));													// This function is called to store the grb value inside a array called temparr
#else
	bit_swap(temparr, adjusted_color);																// This function is called to store the rgb_val inside a array called temparr
#endif	// USE_RGB_VALUE

	for (uint8_t led_cnt = 0; led_cnt < TOTAL_LEDS; led_cnt++)										// Put all the temp data inside the send_value arrays of all the leds that need to be changed
	{
		for(uint8_t i = 0; i < BITS_RGB; i++)
		{
			leds[led_cnt].send_value[i] = temparr[i];												// Storing process
		}
	}

	transctrl.new_rx_val = true;																	// New data is ready to be send
}

//debug ANTON commentaar toevoegen
/*!**********************************************************************************
 * @fn		void addr_led_set_all(uint32_t color, uint8_t brightness)
 *
 * @brief
 *
 * @note
 *
 * @return 	NULL
 *
 ************************************************************************************/
void addr_led_set_color_all(uint32_t color, uint8_t brightness)
{
	for(uint8_t i = 0; i < TOTAL_LEDS; i++)
	{
		if((brightness == 0) || (color == BLACK))
			leds[i].mode = OFF;
		else
			leds[i].mode = ON;
	}

	update_all(color, brightness);
}

/*!**********************************************************************************
 * @fn		void \transfer(void)
 *
 * @brief	Preparing all the RGB or GRB values to send it via the SPI
 *
 * @note	This function will fill the spi_trans array with all the RGB or GRB values
 * 			of all the leds. It will also send this via the SPI-bus that has been
 * 			initialized in the spi_init() function.
 *
 * @return 	NULL
 *
 ************************************************************************************/
void transfer(void)
{
	uint16_t indx = 0;																				// Index variable to keep track of the spi_trans values
	uint8_t spi_trans[DATA_SIZE];																	// Array to store the transfer data in

	if(transctrl.new_rx_val == false)																// No new value to be send
		return;																						// Do nothing, return

	for (uint8_t led_cnt = 0; led_cnt < TOTAL_LEDS; led_cnt++)										// Cycle trough all the leds
	{
		for (uint8_t trans_cnt = 0; trans_cnt < BITS_RGB; trans_cnt++)								// Cycle trough all the bits that need to be send via SPI
		{
			spi_trans[trans_cnt + indx] = leds[led_cnt].send_value[trans_cnt];						// Store all the data inside the spi_trans array to send it later via SPI
		}
		indx = indx + BITS_RGB;																		// Increase indx to stay on track
	}

	uint16_t data_size = sizeof(spi_trans);															// Set data_size, used in spi_transfer()

	HAL_SPI_Transmit(&hspi2, spi_trans, data_size, 1);												// Send the addr led data to the spi_transfer() function, ready to be send

	uint8_t resetdata[40] = {0};																	// send a >50us reset frame (RETcode)
	HAL_SPI_Transmit(&hspi2, resetdata, 40, 1);														// Send reset frame

	transctrl.new_rx_val = false;																	// Data has been send, no new value
}

/*!**********************************************************************************
 * @fn		uint32_t addr_led_get_color(uint8_t led)
 *
 * @brief	Request the RGB value of a certain led
 *
 * @note	To request the RGB value of a certain led, this function can be called.
 * 			It gives back a 24 bits value that equals the current led state
 *
 * @param	led : Led of which the status need to be send back
 *
 * @return 	led RGB value (24 bits)
 *
 ************************************************************************************/
uint32_t addr_led_get_color(uint8_t led)
{
	if (led >= TOTAL_LEDS)																			// If a led is requested that does not exist
		return leds[TOTAL_LEDS-1].RGB_value;														// Return the RGB_value of the last led
	else
		return leds[led].RGB_value;																	// Return the RGB_value of the led that has been requested
}


/*!**********************************************************************************
 * @fn		uint32_t adj_brightness(uint32_t color, uint8_t brightness)
 *
 * @brief	Adjusts the brightness of all LEDS
 *
 * @note	This function adjusts the brightness of the normalized color value
 *			remains the same.
 *
 * @param	norm_rgb_val : the normalized RGB value
 * @param	brightness : a value between 0 and 100 to adjust the brightness of the LEDS
 *
 * @return 	The adjusted RGB brightness value
 *
 ************************************************************************************/
uint32_t adj_brightness(uint32_t color, uint8_t brightness)
{
  	uint32_t normalized_color = 0;																	// variable to store the normalized RGB value in
	uint16_t comb_rgb_val;																			// variable to store the combined RGB bytes in
	float factor;																					// variable to store the devide factor in

	uint8_t R = (color >> (16)) & 0xff;																// Store the RED value
	uint8_t G = (color >> (8)) & 0xff;																// Store the GREEN value
	uint8_t B = color & 0xff;																		// Store the BLUE value

	comb_rgb_val = R + G + B;																		// Add the RGB bytes together

	if (comb_rgb_val > 255)																			// if the combined RGB value is greater then MAX_BRIGHTNESS, calculate the devide factor to get the correct base brightness
	{
		factor = 255 / (float)comb_rgb_val;
		R = (uint8_t)(R * factor);
		G = (uint8_t)(G * factor);
		B = (uint8_t)(B * factor);
	}

	if (brightness != MAX_BRIGHTNESS)																// if brightness equals MAX_BRIGHTNESS (100%) do nothing
	{
		factor = brightness / 100.0;																// factor to adjust brightness
		R = (uint8_t)(R * factor);																	// Multiply the RED value by factor to set its brightness
		G = (uint8_t)(G * factor);																	// Multiply the GREEN value by factor to set its brightness
		B = (uint8_t)(B * factor);																	// Multiply the BLUE value by factor to set its brightness
	}

	normalized_color = normalized_color | R;														// Put the red value in the normalized RBG value
	normalized_color = (normalized_color << 8) | G;													// Put the green value in the normalized RBG value
	normalized_color = (normalized_color << 8) | B;													// Put the blue value in the normalized RBG value

	return normalized_color;																		//return the normalized RGB value (base brightness)
}

/*!**********************************************************************************
 * @fn		void addr_led_fade_out(uint8_t led, uint32_t ledcolor, uint8_t brightness, uint16_t time_ms)
 *
 * @brief	Sets all parameters for the addr_led_fade_out_do() function
 *
 * @param	led : Number of led (starting at 0)
 * @param	ledcolor : a 24 bits value need to be given.
 *			This contains the RGB value that will fade out.
 * @param	brightness : Brightness of the led (0% - 100%)
 * @param	time_ms : duration of the fade out in ms
 *
 * @return 	NULL
 *
 ************************************************************************************/
void addr_led_fade_out(uint8_t led, uint32_t ledcolor, uint8_t brightness, uint16_t time_ms)
{
	memset(&leds[led], 0, sizeof(leds[led]));														// Clear ledfade struct before using it

	leds[led].led				= led;																	// Led number
	leds[led].color				= ledcolor;																// Led color
	leds[led].RGB_value			= ledcolor;															// Store current RGB value
	leds[led].brightness		= brightness;															// Set current brightness
	leds[led].mode				= FADE_OUT;																// Set fade mode
	leds[led].time_fade			= time_ms * TIME_STEP;
}

/*!**********************************************************************************
 * @fn		void addr_led_fade_out_all(uint32_t ledcolor, uint8_t brightness, uint16_t time_ms)
 *
 * @brief	Sets parameters of all leds for the addr_led_fade_out_do() function
 *
 * @param	ledcolor : a 24 bits value need to be given.
 *			This contains the RGB value that will fade out.
 * @param	brightness : Brightness of the led (0% - 100%)
 * @param	time_ms : duration of the fade out in ms
 *
 * @return 	NULL
 *
 ************************************************************************************/
void addr_led_fade_out_all(uint32_t ledcolor, uint8_t brightness, uint16_t time_ms)
{
	for(uint16_t i = 0; i < TOTAL_LEDS; i++)
		addr_led_fade_out(i, ledcolor, brightness, time_ms);
}


/*!**********************************************************************************
 * @fn		void addr_led_fade_out_do(s_cRGB_t * leds)
 *
 * @brief	Calculates led brightness of the led that is fading out
 *
 * @param	leds : pointer to leds struct
 *
 * @return 	NULL
 *
 ************************************************************************************/
void fade_out_do(s_cRGB_t * leds)
{
	float progress;																					// keeps track of time passed as a fraction (between 0 and 1)
	uint32_t RGB = 0;																				// RGB value
	uint8_t R, G, B;																				// red, green and blue values

	R = (leds->color >> (16)) & 0xff;																// RED value at the beginning of the fade
	G = (leds->color >> (8)) & 0xff;																// GREEN value at the beginning of the fade
	B = leds->color & 0xff;																			// BLUE value at the beginning of the fade

	progress = 1 - (float)leds->time_passed / leds->time_fade;										// Time that has passed as a fraction (0-1)

	R *= progress;
	G *= progress;
	B *= progress;

	RGB = (R << 16) | (G << 8) | B;																	// put RGB colors back together

	update_color(leds->led, RGB, (uint8_t)leds->brightness);

	leds->time_passed += TIME_STEP;																	// increment time passed

	if(leds->time_passed > leds->time_fade)															// if
		leds->mode = OFF;

}

/*!**********************************************************************************
 * @fn		void addr_led_fade_in(uint8_t led, uint32_t ledcolor, uint8_t brightness, uint16_t time_ms)
 *
 * @brief	Sets all parameters for the addr_led_fade_in_do() function
 *
 * @param	led : Number of led (starting at 0)
 * @param	ledcolor : a 24 bits value need to be given.
 *			This contains the RGB value that will fade in.
 * @param	brightness : Brightness of the led (0% - 100%)
 * @param	time_ms : duration of the fade in in ms
 *
 * @return 	NULL
 *
 ************************************************************************************/
void addr_led_fade_in(uint8_t led, uint32_t ledcolor, uint8_t brightness, uint16_t time_ms)
{
	memset(&leds[led], 0, sizeof(leds[led]));			// Clear ledfade struct before using it

	leds[led].led				= led;					// Led number
	leds[led].color				= ledcolor;				// color at the beginning of the fade
	leds[led].RGB_value			= ledcolor;				// Store current RGB value
	leds[led].brightness		= brightness;			// Set current brightness
	leds[led].mode				= FADE_IN;				// Set fade mode
	leds[led].time_fade			= time_ms * TIME_STEP;	// Set fade time

}

/*!**********************************************************************************
 * @fn		void addr_led_fade_in_all(uint32_t ledcolor, uint8_t brightness, uint16_t time_ms)
 *
 * @brief	Sets parameters of all leds for the addr_led_fade_in_do() function
 *
 * @param	ledcolor : a 24 bits value need to be given.
 *			This contains the RGB value that will fade in.
 * @param	brightness : Brightness of the led (0% - 100%)
 * @param	time_ms : duration of the fade in in ms
 *
 * @return 	NULL
 *
 ************************************************************************************/
void addr_led_fade_in_all(uint32_t ledcolor, uint8_t brightness, uint16_t time_ms)
{
	for(uint16_t i = 0; i < TOTAL_LEDS; i++)
		addr_led_fade_in(i, ledcolor, brightness, time_ms);
}

/*!**********************************************************************************
 * @fn		void fade_in_do(s_cRGB_t * ledfade)
 *
 * @brief	Calculates led brightness of the led that is fading in.
 *
 * @param	ledfade : pointer to ledfade struct.
 *
 * @return 	NULL
 *
 ************************************************************************************/
void fade_in_do(s_cRGB_t * leds)
{
	float progress;											// keeps track of time passed as a fraction (between 0 and 1)
	uint32_t RGB = 0;										// RGB value
	uint8_t R, G, B;										// red, green and blue values

	progress = (float)leds->time_passed / leds->time_fade;	// Time that has passed as a fraction (0-1)

	R = (leds->color >> (16)) & 0xff;						// RED value at the beginning of the fade
	G = (leds->color >> (8)) & 0xff;						// GREEN value at the beginning of the fade
	B = leds->color & 0xff;									// BLUE value at the beginning of the fade

	R *= progress;
	G *= progress;
	B *= progress;

	RGB = (R << 16) | (G << 8) | B;							// put RGB colors back together

	leds->time_passed += TIME_STEP;							// Increment time passed in ms

	update_color(leds->led, RGB, leds->brightness);

	if(leds->time_passed > leds->time_fade)					// if time has passed
	{
		if(leds->mode == PULSE_IN)							// if led is in PULSE_IN mode
		{
			leds->mode = PULSE_OUT;							// set led to PULSE_OUT mode
			leds->time_passed = 0;							// reset time passed counter
			return;
		}
		leds->mode = ON;									// Set led to ON (led fades to non black color)
	}
}

/*!**********************************************************************************
 * @fn		void addr_led_fade_color(uint8_t led, int32_t ledcolor, int32_t ledcolor_to, uint8_t brightness, uint16_t time_ms)
 *
 * @brief	Sets all parameters for the addr_led_fade_color_do() function
 *
 * @param	led : Number of led (starting at 0)
 * @param	ledcolor : a 24 bits value need to be given. This contains the RGB value at the
 *			start of the fade.
 * @param	ledcolor_to : a 24 bits value need to be given. This contains the RGB value at the
 *			end of the fade.
 * @param	brightness : Brightness of the led (0% - 100%)
 * @param	time_ms : duration of the fade in in ms.
 *
 * @return 	NULL
 *
 ************************************************************************************/
void addr_led_fade_color(uint8_t led, int32_t ledcolor, int32_t ledcolor_to, uint8_t brightness, uint16_t time_ms)
{
	memset(&leds[led], 0, sizeof(leds[led]));														// Clear ledfade struct before using it

	leds[led].led				= led;																// Led number
	leds[led].RGB_value			= ledcolor;															// Store current RGB value
	leds[led].color				= ledcolor;															// Color to fade from
	leds[led].color_to			= ledcolor_to;														// Color to fade to
	leds[led].time_fade			= time_ms * TIME_STEP;												// Duration of the fade
	leds[led].brightness		= brightness;														// Set current brightness
	leds[led].mode				= FADE_COLOR;														// Set fade mode
	leds[led].time_passed		= 0;
}

/*!**********************************************************************************
 * @fn		void addr_led_fade_color_all(int32_t ledcolor, int32_t ledcolor_to, uint8_t brightness, uint16_t time_ms)
 *
 * @brief	Sets parameters of all leds for the addr_led_fade_color_do() function
 *
 * @param	ledcolor : a 24 bits value need to be given. This contains the RGB value at the
 *			start of the fade.
 * @param	ledcolor_to : a 24 bits value need to be given. This contains the RGB value at the
 *			end of the fade.
 * @param	brightness : Brightness of the led (0% - 100%)
 * @param	time_ms : duration of the fade in in ms.
 *
 * @return 	NULL
 *
 ************************************************************************************/
void addr_led_fade_color_all(int32_t ledcolor, int32_t ledcolor_to, uint8_t brightness, uint16_t time_ms)
{
	for(uint16_t i = 0; i < TOTAL_LEDS; i++)
		addr_led_fade_color(i, ledcolor, ledcolor_to, brightness, time_ms);
}

/*!**********************************************************************************
 * @fn		void fade_color_do(s_cRGB_t * leds)
 *
 * @brief	Function that handles color to color fade
 *
 * @param	leds : pointer to leds structure.
 *
 * @return 	NULL
 *
 ************************************************************************************/
void fade_color_do(s_cRGB_t * leds)
{
	float progress;																					// keeps track of time passed as a fraction (between 0 and 1)
  	uint32_t RGB = 0;																				// RGB value
	uint8_t R,G,B;																					// red, green and blue values
	uint8_t R_begin, G_begin, B_begin;
	uint8_t R_end, G_end, B_end;

	R_begin		= (leds->color >> (16)) & 0xff;														// RED value at the beginning of the fade
	G_begin		= (leds->color >> (8)) & 0xff;														// GREEN value at the beginning of the fade
	B_begin		= leds->color & 0xff;																// BLUE value at the beginning of the fade

	R_end		= (leds->color_to >> (16)) & 0xff;													// RED value at the end of the fade
	G_end		= (leds->color_to >> (8)) & 0xff;													// GREEN value at the end of the fade
	B_end		= leds->color_to & 0xff;															// BLUE value at the end of the fade

	progress = (float)leds->time_passed / leds->time_fade;											// Time that has passed as a fraction (0-1)

  	R = (uint8_t)(R_begin + (R_end - R_begin) * progress);											// Calculate the red value, based on time passed and value at the begin and end of the fade
	G = (uint8_t)(G_begin + (G_end - G_begin) * progress);											// Calculate the green value, based on time passed and value at the begin and end of the fade
	B = (uint8_t)(B_begin + (B_end - B_begin) * progress);											// Calculate the blue value, based on time passed and value at the begin and end of the fade

	RGB = RGB | R;																					// Put the red value in the RBG value
	RGB = (RGB << 8) | G;																			// Put the green value in the RBG value
	RGB = (RGB << 8) | B;																			// Put the blue value in the RBG value

	update_color(leds->led, RGB, leds->brightness);										// update RGB colors

	leds->time_passed += TIME_STEP;																	// Increment time passed in ms

	if(leds->time_passed >= leds->time_fade)														// If the time has passed
		leds->mode = ON;																			// Set led to ON (led fades to non black color)
}

/*!**********************************************************************************
 * @fn		void addr_led_pulse(uint8_t led, int32_t ledcolor, uint8_t brightness, uint16_t time_ms)
 *
 * @brief	Sets parameters of led for addr_led_fade_pulse_do() function
 *
 * @param	led : Number of led (starting at 0)
 * @param	ledcolor : a 24 bits value need to be given. This contains the RGB value of the pulsing
			color at full brightness
 * @param	brightness : Brightness of the led (0% - 100%)
 * @param	time_ms : duration of the fade in in ms.
 *
 * @return 	NULL
 *
 ************************************************************************************/
void addr_led_pulse(uint8_t led, int32_t ledcolor, uint8_t brightness, uint16_t time_ms)
{
	if ((leds[led].mode == PULSE_IN) || (leds[led].mode == PULSE_OUT))								// Led pulse is already active
		return;																						// Return, do nothing

	memset(&leds[led], 0, sizeof(leds[led]));														// Clear ledfade struct before using it

	leds[led].led				= led;																// Led number
	leds[led].color				= ledcolor;															// Led color
	leds[led].RGB_value			= ledcolor;															// Store current RGB value
	leds[led].brightness		= brightness;														// Set current brightness
	leds[led].mode				= PULSE_IN;															// Set fade mode
	leds[led].time_fade			= (time_ms * TIME_STEP) / 2;										// time fade in ms, 1/2 time for fade in, 1/2 time for fade out
}

/*!**********************************************************************************
 * @fn		void addr_led_pulse_all(int32_t ledcolor, uint8_t brightness, uint16_t time_ms)
 *
 * @brief	Sets parameters of all leds for the addr_led_fade_pulse_do() function
 *
 * @param	ledcolor : a 24 bits value need to be given. This contains the RGB value of the pulsing
			color at full brightness
 * @param	brightness : Brightness of the led (0% - 100%)
 * @param	time_ms : duration of the fade in in ms.
 *
 * @return 	NULL
 *
 ************************************************************************************/
void addr_led_pulse_all(int32_t ledcolor, uint8_t brightness, uint16_t time_ms)
{
	for(uint16_t i = 0; i < TOTAL_LEDS; i++)
		addr_led_pulse(i, ledcolor, brightness, time_ms);
}

/*!**********************************************************************************
 * @fn		void addr_led_set_brightness(uint8_t brightness)
 *
 * @brief	sets led brightness
 *
 * @param	led : Number of led (starting at 0)
 * @param	brightness : Brightness of the led (0% - 100%)
 *
 * @return 	NULL
 *
 ************************************************************************************/
void addr_led_set_brightness(uint8_t led, uint8_t brightness)
{
	if (led >= TOTAL_LEDS)																			// Led may not be higher then TOTAL_LEDS, that led would not exist
		led = TOTAL_LEDS-1;																			// Set led to the highest available led

	leds[led].brightness = brightness;																//store brightness

	transctrl.new_rx_val = true;																	//set new data flag
}

/*!**********************************************************************************
 * @fn		void addr_led_set_brightness_all(uint8_t brightness)
 *
 * @brief	sets brightness of all leds
 *
 * @param	brightness : Brightness of the led (0% - 100%)
 *
 * @return 	NULL
 *
 ************************************************************************************/
void addr_led_set_brightness_all(uint8_t brightness)
{
	for(uint8_t i = 0; i < TOTAL_LEDS; i++)															//loop through all leds
		leds[i].brightness = brightness;															//store brightness

	transctrl.new_rx_val = true;																	//set new data flag
}

/*!**********************************************************************************
 * @fn		uint8_t addr_led_get_brightness(uint8_t led)
 *
 * @brief	get led brightness
 *
 * @param	led : Number of led (starting at 0)
 *
 * @return	led brightness
 *
 ************************************************************************************/
uint8_t addr_led_get_brightness(uint8_t led)
{
	if (led >= TOTAL_LEDS)																			// Led may not be higher then TOTAL_LEDS, that led would not exist
		led = TOTAL_LEDS-1;																			// Set led to the highest available led

	return(leds[led].brightness);																	//return led brightness
}

/*!**********************************************************************************
 * @fn		e_ledmode_t addr_led_get_mode (uint8_t led)
 *
 * @brief	gets current led mode
 *
 * @param	led : Number of led (starting at 0)
 *
 * @return 	current led mode
 *
 ************************************************************************************/
e_ledmode_t addr_led_get_mode (uint8_t led)
{
	if (led >= TOTAL_LEDS)		// Led may not be higher then TOTAL_LEDS.
		led = TOTAL_LEDS-1;		// Set led to the highest available led

	return leds[led].mode;
}

/*!**********************************************************************************
 * @fn		void addr_led_do(void)
 *
 * @brief	Handles addressable leds fade functions, and updates the leds with their
 *			new color.
 *
 * @note	The following functions trigger these cases:
 *
 *			ON			: addr_led_set_brightness() and addr_led_set_brightness_all()
 *			FADE_IN		: addr_led_fade_in() and addr_led_fade_in_all()
 *			FADE_OUT	: addr_led_fade_out() and addr_led_fade_out_all()
 *			FADE_COLOR	: addr_led_fade_color() and addr_led_fade_color_all()
 *			PULSE_IN	: addr_led_pulse() and addr_led_pulse_all()
 *			PULSE_OUT	: addr_led_pulse() and addr_led_pulse_all()
 *
 * @return 	NULL
 *
 ************************************************************************************/
void addr_led_do(void)
{
	for(uint8_t led = 0; led < TOTAL_LEDS; led++)			// Loop through all leds
	{
		if(timer_is_flag(T1MS) && (leds[led].mode != OFF))	// if 1ms has passed and if fade is active
		{
			switch(leds[led].mode)							// Check what mode the led is in
			{
			  	/*---------------------------------------------------------------------
				 | ADDR_LED_FADE : ON
				 --------------------------------------------------------------------*/
				case ON:								// updates the led(s) when addr_led_set_brightness()
														// or addr_led_set_brightness_all() are called
					if(transctrl.new_rx_val == true)	// if a new value is present, update led
						update_color(led, leds[led].RGB_value, leds[led].brightness);
					break;
				/*---------------------------------------------------------------------
				 | ADDR_LED_FADE : FADE_IN
				 --------------------------------------------------------------------*/
				case FADE_IN:
					fade_in_do(&leds[led]);	// Call fade in function
					break;

				/*---------------------------------------------------------------------
				 | ADDR_LED_FADE : FADE_OUT
				 --------------------------------------------------------------------*/
				case FADE_OUT:
					fade_out_do(&leds[led]);	// Call fade out function
					break;

				/*---------------------------------------------------------------------
				 | ADDR_LED_FADE : FADE_COLOR
				 --------------------------------------------------------------------*/
				case FADE_COLOR:
					fade_color_do(&leds[led]);	// Call color fade function
					break;

				/*---------------------------------------------------------------------
				 | ADDR_LED_PULSE : PULSE_IN
				 --------------------------------------------------------------------*/
				case PULSE_IN:
					fade_in_do(&leds[led]);	// Call pulse function
					break;

				/*---------------------------------------------------------------------
				 | ADDR_LED_PULSE : PULSE_OUT
				 --------------------------------------------------------------------*/
				case PULSE_OUT:
					fade_out_do(&leds[led]);	// Call pulse function
					break;

				default:
					break;
			}
		}
	}
	transfer();									// Update leds, transfer data through SPI
}
