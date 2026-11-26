/*
 * main_module.h
 *
 *  Created on: 15 sep 2026
 *      Author: A_Wil
 */

#ifndef INC_MAIN_MODULE_H_
#define INC_MAIN_MODULE_H_


#include "main.h"
#include "stdbool.h"
#include <general_settings.h>


typedef enum
{
	GAME_STARTUP				= 0,
	GAME_IDLE,
	GAME_INIT_LEVEL_SETUP,
	GAME_INIT_DISCOVERY,
	GAME_INIT_CONFIGURE,
	GAME_LOOP,
	GAME_SCORESCREEN,
}GAME_State_t;

typedef struct
{
//	 * - howmany modules
//	 * - module IDs[]
//	 * - difficulty per module[]
	//

	// start time in mm:ss
	uint8_t start_time[2];
	uint8_t max_strikes;
	uint8_t game_module_count;
	// selected game module IDs (position in the array determines the physical position)
	// positions are initialized at the lsb positions, they need to be repositioned based on the connected positions.
	uint16_t game_module_ID[MAX_GAME_MODULES];
	uint16_t game_module_difficulty[MAX_GAME_MODULES];
	uint32_t external_led_count;
	// above a certain difficulty, other modes can be activated, like blinking, fading or multicolor.
	uint8_t external_led_difficulty;

}Level_TypeDef;

typedef struct
{
	uint8_t slave_int_counter;											//store the amount of slave interrupts received


	//Game state
	GAME_State_t game_state;
	// modules currently plugged in
	uint8_t connected_modules[MAX_GAME_MODULES];
	// module event time mm, ss and msms (the time each module was completed or caused a strike)
	uint8_t module_event_time[3][MAX_GAME_MODULES];

	// selected level
	/*
	 * 	uint8_t start_time[2];
	 * 	uint8_t module_count;
	 * 	uint16_t game_module_ID[MAX_GAME_MODULES];
	 * 	uint16_t module_difficulty[MAX_GAME_MODULES];
	 * 	uint32_t external_led_count;
	 *  above a certain difficulty, other modes can be activated, like blinking, fading or multicolor.
	 *  uint8_t external_led_difficulty;
	 */
	Level_TypeDef level;
	// current amount of strikes (amount of mistakes made)
	uint8_t current_strikes;
	// external LED color
	uint32_t external_led_color;
	// external led mode
	uint8_t external_led_mode;
	// external led brightness
	uint8_t external_led_brightness;
	// time remaining mm, ss and msms when the game ended.
	uint16_t time_remaining[3];
	// Active 3V3 power rail mask
	uint16_t power_3V3_mask;
	// Active 5V power rail mask
	uint16_t power_5V_mask;

}Game_Data_TypeDef;


typedef struct
{
	//STRUCT WITH ACTIVE MODULES
}Active_Modules_TypeDef;


/*****************************************
 * MAIN MODULE SETTINGS
 ****************************************/
#define MODULE_1_INT_PIN									SLAVE_1_INT_Pin
#define MODULE_2_INT_PIN									SLAVE_2_INT_Pin
#define MODULE_3_INT_PIN									SLAVE_3_INT_Pin
//#define MODULE_4_INT_PIN									SLAVE_4_INT_Pin
//#define MODULE_5_INT_PIN									SLAVE_5_INT_Pin


/*****************************************
 * COMMUNICATION DEFINES
 ****************************************/
#define NOT_READY											UINT8_C(0x00)
#define READ_READY											UINT8_C(0x01)
#define WRITE_READY											UINT8_C(0x02)

/*****************************************
 * MAIN MODULE DEFINES
 ****************************************/
#define MODULE_DEV_ADDR										MAIN_MODULE_DEV_ADDR

/*****************************************
 * GAMESTATUS DEFINES
 ****************************************/


/*****************************************
 * GAMESINFO DEFINES
 ****************************************/


/*****************************************
 * GLOBAL FUNCTION DEFINES
 *
 * "get" functions read from the main_module_data register map
 *
 * "read" functions read data from the game modules through i2c
 *
 ****************************************/

void app_mm_init(void);
void mm_process_comm_do(void);
void app_mm_scan_modules(void);
//uint8_t mm_handle_int_data(Game_Data_TypeDef *pgame_data);

/*!**********************************************************************************
 * @fn      uint16_t app_get_conn_modules_mask(void)
 *
 * @brief   Reads and returns the 16-bit bitmask of currently connected game modules.
 *
 * @param   None
 *
 * @note    Extracts the LSB and masked MSB registers from main_module_data and
 *          combines them into a single 16-bit bitmask, where bits 0 to 10 (from
 *          LSB to MSB) represent the connection state of game modules 1 to 11.
 *
 * @return  uint16_t  16-bit bitmask of connected modules (game modules 1–11 mapped from LSB to MSB).
 ************************************************************************************/
uint16_t app_get_conn_modules_mask(void);
void app_gameloop_do(void);
void app_update_data_do(void);

/*!**********************************************************************************
 * @fn      void app_set_mm_game_status(GAME_State_t state)
 *
 * @brief   Updates the current game state in both the Main Module's data structure
 *          (GAME_STATUS register) and the game_data struct.
 *
 * @param[in] state  The new GAME_State_t value to set.
 *
 * @return  None.
 ************************************************************************************/
void app_set_mm_game_status(GAME_State_t state);


/*!**********************************************************************************
 * @fn      void app_set_mm_level(uint16_t level)
 *
 * @brief   Stores the selected 16-bit level value into the Main Module's level
 *          registers (LSB and MSB).
 *
 * @param[in] level  16-bit level value to store.
 *
 * @return  None.
 ************************************************************************************/
void app_set_mm_level(uint16_t level);


/*!**********************************************************************************
 * @fn      uint16_t app_get_mm_level(void)
 *
 * @brief   Reads and reconstructs the 16-bit level value from the Main Module's
 *          level registers (LSB and MSB).
 *
 * @return  The current 16-bit level value stored in the Main Module registers.
 ************************************************************************************/
uint16_t app_get_mm_level(void);


/*!**********************************************************************************
 * @fn      void app_set_gm_level(uint8_t dev_addr)
 *
 * @brief   Transmits the Main Module's selected level (LSB and MSB) via I2C
 *          to a single Game Module.
 *
 * @param[in] dev_addr  I2C device address of the target Game Module (0x11 to 0x1B).
 *
 * @return  None.
 ************************************************************************************/
void app_set_gm_level(uint8_t dev_addr);


/*!**********************************************************************************
 * @fn      void app_set_gm_level_play(void)
 *
 * @brief   Iterates through all game module slots and sends the Main Module's
 *          active level value to each active module selected for the current level.
 *
 * @return  None.
 ************************************************************************************/
void app_set_gm_level_play(void);


/*!**********************************************************************************
 * @fn      void app_read_game_module_id(uint8_t dev_address)
 *
 * @brief   Reads the game ID from a connected game module over I2C and stores it
 *          in the main module register map.
 *
 * @param   dev_address  I2C slave address of the target game module (0x11 to 0x1B for modules 1–11).
 *
 * @note    Validates the device address, calculates the corresponding LSB/MSB register
 *          offset in main_module_data (0x11 to 0x26), and reads GM_GAME_ID_SIZE bytes
 *          from the module's GM_GAME_ID_REG register. Invalid addresses are ignored.
 *
 * @return  None
 ************************************************************************************/
void app_read_game_module_id(uint8_t dev_address);

/*!**********************************************************************************
 * @fn      void app_set_3v3_pwr_rail(uint8_t dev_address)
 *
 * @brief   Enables the 3.3V power rail for the specified game module and updates
 *          the 3v3 power mask in the main module register map.
 *
 * @param   dev_address  I2C slave address of the target game module (0x11 to 0x1B for modules 1–11).
 *
 * @note    Translates dev_address to module position (1–11), asserts the corresponding
 *          3.3V enable GPIO pin (modules 1–2 are always powered; 3–5 use EN_3V3_2;
 *          6–8 use EN_3V3_3; 9–11 use EN_3V3_4), and sets the corresponding bit in
 *          MM_POWER_3V3_REG. Invalid addresses are ignored.
 *
 *         	a delay of approx 75ms is required after powering on a module.
 *
 * @return  None
 ************************************************************************************/
void app_set_3v3_pwr_rail(uint8_t dev_address);

/*!**********************************************************************************
 * @fn      void app_set_5v_pwr_rail(uint8_t dev_address)
 *
 * @brief   Enables the 5V power rail for the specified game module and updates
 *          the 5v power mask in the main module register map.
 *
 * @param   dev_address  I2C slave address of the target game module (0x11 to 0x1B for modules 1–11).
 *
 * @note    Translates dev_address to module position (1–11), asserts the corresponding
 *          5V enable GPIO pin (modules 1–2 use EN_5V_1; 3–5 use EN_5V_2;
 *          6–8 use EN_5V_3; 9–11 use EN_5V_4), and sets the corresponding bit in
 *          MM_POWER_5V_REG. Invalid addresses are ignored.
 *
 *         	5V rail may not be enabled if the 3V3 rail is disabled
 *
 * @return  None
 ************************************************************************************/
void app_set_5v_pwr_rail(uint8_t dev_address);

/*!**********************************************************************************
 * @fn      void app_reset_3v3_pwr_rail(uint8_t dev_address)
 *
 * @brief   Disables the 3.3V power rail for the specified game module and updates
 *          the power status mask in the main module register map.
 *
 * @param   dev_address  I2C slave address of the target game module (0x11 to 0x1B for modules 1–11).
 *
 * @note    Clears the module's bit in MM_POWER_3V3_REG and de-asserts the corresponding
 *          3.3V enable GPIO pin (EN_3V3_2 for 3–5, EN_3V3_3 for 6–8, EN_3V3_4 for 9–11)
 *          only when all modules sharing that rail are disabled. Modules 1–2 remain powered.
 *          Invalid addresses are ignored.
 *
 *
 * @return  None
 ************************************************************************************/
void app_reset_3v3_pwr_rail(uint8_t dev_address);

/*!**********************************************************************************
 * @fn      void app_reset_5v_pwr_rail(uint8_t dev_address)
 *
 * @brief   Disables the 5V power rail for the specified game module and updates
 *          the power status mask in the main module register map.
 *
 * @param   dev_address  I2C slave address of the target game module (0x11 to 0x1B for modules 1–11).
 *
 * @note    Clears the module's bit in the 5V power register and de-asserts the corresponding
 *          5V enable GPIO pin when all modules sharing that rail are disabled.
 *          Invalid addresses are ignored.
 *
 * @return  None
 ************************************************************************************/
void app_reset_5v_pwr_rail(uint8_t dev_address);

void app_read_game_module_id(uint8_t dev_address);
void app_read_game_module_id_all(void);
uint16_t app_get_game_module_id(uint8_t dev_address);



/*!**********************************************************************************
 * @fn		void app_set_gm_module_status(GAME_STATUS_t status, uint8_t module_pos)
 *
 * @brief	application function that sets the module status (active, not active)
 * 			for a specific module position (1-11)
 *
 * @note
 *
 * @param	status		: GAME_END = inactive (end game)
 * 					  	  GAME_START = active (start game)
 * @param	module_pos	: the physical position of the game module (1-11)
 *
 * @return 	NULL
 *
 ************************************************************************************/
void app_set_gm_module_status(GAME_STATUS_t status, uint8_t module_pos);


void app_set_gm_module_status_play(GAME_STATUS_t status);


/*!**********************************************************************************
 * @fn		void app_set_gm_module_status_all(GAME_STATUS_t status)
 *
 * @brief	application function that sets the module status (active, not active)
 * 			for all connected game modules.
 *
 * @note
 *
 * @param	status		: GAME_END = inactive (end game)
 * 					  	  GAME_START = active (start game)
 *
 * @return 	NULL
 *
 ************************************************************************************/
void app_set_gm_module_status_all(GAME_STATUS_t status);

void app_read_gm_module_status(uint8_t module_pos);
void app_read_gm_module_status_all(void);
uint8_t app_get_gm_module_status(uint8_t module_pos);

uint8_t app_get_gm_module_status_complete_play(void);

/*!**********************************************************************************
 * @fn		void app_set_gm_difficulty(uint16_t difficulty ,uint8_t module_pos)
 *
 * @brief	application function that sets the game module difficulty
 *
 * @note
 *
 * @param	difficulty	: difficulty of the game module as a 16bit value 0-65535
 *
 * @param	module_pos	: the physical position of the game module (1-11)
 *
 * @return 	NULL
 *
 ************************************************************************************/
void app_set_gm_difficulty(uint16_t difficulty ,uint8_t module_pos);


/*!**********************************************************************************
 * @fn      void app_set_gm_difficulty_play(void)
 *
 * @brief   Iterates through all game module slots and sends the configured level
 *          difficulty to each active module selected for the current level.
 *
 * @return  None.
 ************************************************************************************/
void app_set_gm_difficulty_play(void);


/*!**********************************************************************************
 * @fn      void app_set_mm_start_time(void)
 *
 * @brief   Copies the predetermined start time (minutes and seconds) from game_data
 *          into the Main Module's START_TIME and seven-segment display time registers.
 *
 * @return  None.
 ************************************************************************************/
void app_set_mm_start_time(void);


/*!**********************************************************************************
 * @fn      void app_set_gm_start_time(uint8_t dev_addr)
 *
 * @brief   Transmits the Main Module's START_TIME registers (minutes and seconds)
 *          via I2C to a single Game Module.
 *
 * @param[in] dev_addr  I2C device address of the target Game Module (0x11 to 0x1B).
 *
 * @return  None.
 ************************************************************************************/
void app_set_gm_start_time(uint8_t dev_addr);


/*!**********************************************************************************
 * @fn      void app_set_gm_start_time_play(void)
 *
 * @brief   Iterates through all game module slots and sends the Main Module's
 *          START_TIME to each active module selected for the current level.
 *
 * @return  None.
 ************************************************************************************/
void app_set_gm_start_time_play(void);


/*!**********************************************************************************
 * @fn      void app_set_gm_ext_rgb_led(uint8_t dev_addr)
 *
 * @brief   Transmits the Main Module's EXTERNAL_RGB_LED register data via I2C
 *          to a single Game Module.
 *
 * @param[in] dev_addr  I2C device address of the target Game Module (0x11 to 0x1B).
 *
 * @return  None.
 ************************************************************************************/
void app_set_gm_ext_rgb_led(uint8_t dev_addr);


/*!**********************************************************************************
 * @fn      void app_set_gm_ext_rgb_led_play(void)
 *
 * @brief   Iterates through all game module slots and sends the Main Module's
 *          EXTERNAL_RGB_LED configuration to each active module selected for the
 *          current level.
 *
 * @return  None.
 ************************************************************************************/
void app_set_gm_ext_rgb_led_play(void);


uint8_t app_get_gm_strike(uint8_t module_pos);
uint8_t app_get_gm_strike_play(void);
void app_set_mm_max_strikes(void);
uint8_t app_get_mm_max_strikes(void);
void app_set_gm_max_strikes(uint8_t pos);
void app_set_gm_max_strikes_play(void);

#endif /* INC_MAIN_MODULE_H_ */
