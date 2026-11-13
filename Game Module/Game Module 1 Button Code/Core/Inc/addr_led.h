
/**
 * @file addr_led.h
 * @author A Willigenburg
 * @date 03-03-2023
 * @brief File contains functions to control addressable LEDs
 */

#ifndef ADDR_LED_H_
#define ADDR_LED_H_

// For STM32 this library is configured to work correctly with a Baud Rate of 12.0 MBits/s
// SPI mode set to Transmit Only Master
// Frame Format set to Motorola
// Data Size set to 8 Bits
// First Bit set to MSB First
// Clock Polarity (CPOL) set to High
// Clock Phase(CPHA) set to 2 Edge
// CRC Calculation set to Disabled

// for extra info about neopixels https://learn.adafruit.com/adafruit-neopixel-uberguide/advanced-coding
// Run order = Groen, Rood, Blauw

#include <stdlib.h>
#include <string.h>
#include <stdint.h>

typedef enum
{
  OFF = 0,
  ON,
  FADE_IN,
  FADE_OUT,
  FADE_COLOR,
  PULSE_IN,
  PULSE_OUT
} e_ledmode_t;

/******************************************************************************
 Options
 *****************************************************************************/
#define USE_RGB_VALUE
#define TOTAL_LEDS				16
#define HSPI					hspi1																//!< set spi handle

/******************************************************************************
 Defines
 *****************************************************************************/
#define RGB_mask 			0x800000
#define MAX_BRIGHTNESS		100																		//!< Max brightness in percentages
#define LOGIC_ONE_SEND		0b11111100																//!< value to send a logic 1 through SPI	(1 code)
#define LOGIC_ZERO_SEND		0b11000000																//!< value to send a logic 0 through SPI	(0 code)
#define MAX_RGB_VALUE		0xffffff																//!< Max RGB value in hex
#define BITS_RGB			24																		//!< Amount of bits in the RGB value
#define DATA_SIZE			TOTAL_LEDS * BITS_RGB													//!< set the DATA_SIZE in bits
#define TIME_STEP			2																		//!< time steps in ms

/******************************************************************************
 Colors defined
 *****************************************************************************/
#define		BLACK			0x000000
#define 	RED				0xff0000
#define 	GREEN			0x00ff00
#define 	BLUE 			0x0000ff
#define 	YELLOW 			0xffff00
#define 	VIOLET 			0xff00ff
#define 	CYAN 			0x00ffff
#define 	WHITE 			0xffffff
#define		PURPLE			0x9000F0

/******************************************************************************
 Global prototypes
 *****************************************************************************/
void		addr_led_init				(void);
void		addr_led_set_color			(uint8_t led, uint32_t color, uint8_t brightness);
uint32_t	addr_led_get_color			(uint8_t led);
void		addr_led_set_color_all		(uint32_t color, uint8_t brightness);
void		addr_led_fade_out			(uint8_t led, uint32_t ledcolor, uint8_t brightness, uint16_t time_ms);
void		addr_led_fade_out_all		(uint32_t ledcolor, uint8_t brightness, uint16_t time_ms);
void		addr_led_fade_in			(uint8_t led, uint32_t ledcolor, uint8_t brightness, uint16_t time_ms);
void		addr_led_fade_in_all		(uint32_t ledcolor, uint8_t brightness, uint16_t time_ms);
void		addr_led_fade_color			(uint8_t led, int32_t ledcolor, int32_t ledcolor_to, uint8_t brightness, uint16_t time_ms);
void		addr_led_fade_color_all		(int32_t ledcolor, int32_t ledcolor_to, uint8_t brightness, uint16_t time_ms);
void		addr_led_pulse				(uint8_t led, int32_t ledcolor, uint8_t brightness, uint16_t time_ms);
void		addr_led_pulse_all			(int32_t ledcolor, uint8_t brightness, uint16_t time_ms);
void		addr_led_do					(void);
void		addr_led_set_brightness		(uint8_t led, uint8_t brightness);
uint8_t		addr_led_get_brightness		(uint8_t led);
void		addr_led_set_brightness_all	(uint8_t brightness);
e_ledmode_t	addr_led_get_mode			(uint8_t led);

#endif /* ADDR_LED_H_ */
