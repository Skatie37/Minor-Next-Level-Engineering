/*
 * general_settings.h
 *
 *  Created on: 19 sep 2026
 *      Author: A_Wil
 */

#ifndef INC_GENERAL_SETTINGS_H_
#define INC_GENERAL_SETTINGS_H_

#include <main.h>



/*********************************************
 * MAIN MODULE DATA STRUCTURE
 ********************************************/
typedef struct __attribute__((packed))
{
	/************************************************************
	 * IF YOU MAKE CHANGES HERE, ADJUST THE MODULE DEFINES
	 ***********************************************************/
	//BYTE 0 (0x00)
	uint8_t DEV_ADDR;

	//BYTE 1-2 (0x01-0x02)
	uint8_t GAME_ID[2];

	//BYTE 3 (0x03)
	uint8_t ERR_CODE;

	//BYTE 4 (0x04)
	uint8_t GAME_STATUS;

	//BYTE 5-6 (0x05 - 0x06)
	uint8_t LEVEL[2];

	//BYTE 7-8 (0x07 - 0x08)
	uint8_t START_TIME[2];

	//BYTE 9 (0x09)
	uint8_t RESERVED_2;

	//BYTE 10-11 (0x0A - 0x0B)
	uint8_t POWER_3V3[2];

	//BYTE 12-13 (0x0B - 0x0D)
	uint8_t POWER_5V[2];

	//BYTE 14-15 (0x0E-0x0F)
	uint8_t CONN_MOD[2];

	//BYTE 16 (0x10)
	uint8_t DUMMY_ADDR_1;

	//BYTE 17-38 (0x11-0x26)
	uint8_t GAME_MOD_ID[22];

	//BYTE 39 - 47 (0x27 - 0x2F)
	uint8_t RESERVED_3[9];

	//BYTE 48 (0x30)
	uint8_t DUMMY_ADDR_2;

	//BYTE 49 (0x31)
	uint8_t RESERVED_4;

	//BYTE 50 (0x32)
	uint8_t SS_TIME_STATUS;

	//BYTE 51 - 53 (0x33 - 0x35)
	uint8_t SS_TIME[3];

	//BYTE 54 (0x36)
	uint8_t EXTERNAL_RGB_LED_DIFF;

	//BYTE 55 - 57 (0x37 - 0x39)
	uint8_t EXTERNAL_RGB_LED[3];

	//BYTE 58 (0x3A)
	uint8_t MAX_STRIKES;

	//BYTE 59 - 63 (0x3B - 0x3F)
	uint8_t RESERVED_5[5];

	//BYTE 64 (0x40)
	uint8_t DUMMY_ADDR_3;

	//BYTE 65-86 (0x41 - 0x56)
	uint8_t GAME_MOD_SUB[22];

	//BYTE 87 - 95 (0x57 - 0x5F)
	uint8_t RESERVED_17[9];

	//BYTE 96 (0x60)
	uint8_t DUMMY_ADDR_4;

	//BYTE 97-107 (0x61-0x6B)
	uint8_t MODULE_STATUS[11];

	//BYTE 108 - 111 (0x6C - 0x6F)
	uint8_t RESERVED_18[4];

	//BYTE 112-133 (0x70-0x85)
	uint8_t GAME_MOD_DIFF[22];

	//BYTE 134 - 143 (0x86 - 0x8F)
	uint8_t RESERVED_19[10];

	//BYTE 144 (0x90)
	uint8_t DUMMY_ADDR_5;

	//BYTE 145 - 159 (0x91 - 0x9F)
	uint8_t RESERVED_20[15];

	//BYTE 160 (0xA0)
	uint8_t DUMMY_ADDR_6;

}Data_Structure_MainModule_TypeDef;


/*********************************************
 * GAME MODULE DATA STRUCTURE
 ********************************************/
typedef struct __attribute__((packed))
{
	/************************************************************
	 * IF YOU MAKE CHANGES HERE, ADJUST THE MODULE DEFINES
	 ***********************************************************/
	//BYTE 0 (0x00)
	uint8_t DEV_ADDR;													// this is based on the game module position

	//BYTE 1-2 (0x01-0x02)
	uint8_t GAME_ID[2];

	//BYTE 3 (0x03)
	uint8_t ERR_CODE;

	//BYTE 4 (0x04)
	uint8_t GAME_STATUS;

	//BYTE 5 (0x05)
	uint8_t MODULE_STATUS;

	//BYTE 6-20 (0x06 - 0x14)
	uint8_t RESERVED_2[15];

	//BYTE 21 (0x15)
	uint8_t GAME_MOD_SUB;

	//BYTE 22-23 (0x16-0x17)
	uint8_t GAME_MOD_DIFF[2];

	//BYTE 24-25 (0x18 - 0x19)
	uint8_t LEVEL[2];

	//BYTE 26-27 (0x1A - 0x1B)
	uint8_t START_TIME[2];

	//BYTE 28 (0x1C)
	uint8_t SS_TIME_STATUS;

	//BYTE 29-31 (0x1D - 0x1F)
	uint8_t SS_TIME[3];

	//BYTE 32-35 (0x20 - 0x23)
	uint8_t EXTERNAL_RGB_LED[4];

	//BYTE 36 (0x24)
	uint8_t MAX_STRIKES;

	//BYTE 37-47 (0x25 - 0x2F)
	uint8_t RESERVED_3[11];

	//BYTE 48 (0x30)
	uint8_t DUMMY_ADDR_1;

	//BYTE 49 - 63 (0x31 - 0x3F)
	uint8_t RESERVED_4[15];

	//BYTE 64 (0x40)
	uint8_t DUMMY_ADDR_2;

	//BYTE 65 - 79 (0x41 - 0x4F)
	uint8_t RESERVED_5[15];

	//BYTE 80 (0x50)
	uint8_t DUMMY_ADDR_3;

	//BYTE 81 - 95 (0x51 - 0x5F)
	uint8_t RESERVED_6[15];

	//BYTE 96 (0x60)
	uint8_t DUMMY_ADDR_4;

	//BYTE 97 - 111 (0x61 - 0x6F)
	uint8_t RESERVED_7[15];

	//BYTE 112 (0x70)
	uint8_t DUMMY_ADDR_5;


}Data_Structure_GameModule_TypeDef;


typedef struct
{
	/************************************************************
	 * IF YOU MAKE CHANGES HERE, ADJUST THE HEADER FRAME DEFINES
	 ***********************************************************/

	//BYTE 7
	uint8_t DataSizeMSB;

	//BYTE 6
	uint8_t DataSizeLSB;

	//BYTE 5
	uint8_t WriteToReadFromAddr;

	//BYTE 4
	uint8_t ReadWriteAddr;

	//BYTE 3
	uint8_t RW_DRDY;

	//BYTE 2
	uint8_t game_id_MSB;

	//BYTE 1
	uint8_t game_id_LSB;

	//BYTE 0
	uint8_t Device_address;

}Header_Frame_TypeDef;

/*****************************************
 * GAME SETTINGS
 ****************************************/
#define MAX_GAME_MODULES										UINT8_C(11)			//  11 modules

#define MODULE_ID_BUTTON										UINT16_C(1)
#define MODULE_ID_SIMONSAYS										UINT16_C(2)
#define MODULE_ID_COLORMIXER									UINT16_C(3)
#define MODULE_ID_MAZE											UINT16_C(4)

/*****************************************
 * MODULE POSITIONS
 ****************************************/
#define MAIN_MODULE_DEV_ADDR									UINT8_C(0x10)

#define GAME_MODULE_1_DEV_ADDR									UINT8_C(0x11)
#define GAME_MODULE_2_DEV_ADDR									UINT8_C(0x12)
#define GAME_MODULE_3_DEV_ADDR									UINT8_C(0x13)
#define GAME_MODULE_4_DEV_ADDR									UINT8_C(0x14)
#define GAME_MODULE_5_DEV_ADDR									UINT8_C(0x15)
#define GAME_MODULE_6_DEV_ADDR									UINT8_C(0x16)
#define GAME_MODULE_7_DEV_ADDR									UINT8_C(0x17)
#define GAME_MODULE_8_DEV_ADDR									UINT8_C(0x18)
#define GAME_MODULE_9_DEV_ADDR									UINT8_C(0x19)
#define GAME_MODULE_10_DEV_ADDR									UINT8_C(0x1A)
#define GAME_MODULE_11_DEV_ADDR									UINT8_C(0x1B)


/*****************************************
 * MAIN MODULE DEFINES
 ****************************************/
//TODO why size ff?
#define MM_MODULE_DATA_STRUCT_SIZE								0xFF

// DUMMY_ADDR_4 default value (0x66)
#define MM_DUMMY_ADDR_SIZE										UINT8_C(0x01)
#define MM_DUMMY_ADDR_6_REG										UINT8_C(0xA0)
#define MM_DUMMY_ADDR_6_DEFAULT									UINT8_C(0x66)

// DUMMY_ADDR_4 default value (0x55)
#define MM_DUMMY_ADDR_5_REG										UINT8_C(0x90)
#define MM_DUMMY_ADDR_5_DEFAULT									UINT8_C(0x55)


#define MM_GAME_MOD_11_DIFF_REG									UINT8_C(0x84)
#define MM_GAME_MOD_10_DIFF_REG									UINT8_C(0x82)
#define MM_GAME_MOD_9_DIFF_REG									UINT8_C(0x80)
#define MM_GAME_MOD_8_DIFF_REG									UINT8_C(0x7E)
#define MM_GAME_MOD_7_DIFF_REG									UINT8_C(0x7C)
#define MM_GAME_MOD_6_DIFF_REG									UINT8_C(0x7A)
#define MM_GAME_MOD_5_DIFF_REG									UINT8_C(0x78)
#define MM_GAME_MOD_4_DIFF_REG									UINT8_C(0x76)
#define MM_GAME_MOD_3_DIFF_REG									UINT8_C(0x74)
#define MM_GAME_MOD_2_DIFF_REG									UINT8_C(0x72)
#define MM_GAME_MOD_1_DIFF_REG									UINT8_C(0x70)

#define MM_GAME_MOD_DIFF_SIZE									UINT8_C(0x02)
#define MM_GAME_MOD_DIFF_DEFAULT								UINT8_C(0x00)
#define MM_GAME_MOD_DIFF_ERROR									UINT16_C(0xFFFF)


#define MM_MODULE_11_STATUS_REG									UINT8_C(0x6B)
#define MM_MODULE_10_STATUS_REG									UINT8_C(0x6A)
#define MM_MODULE_9_STATUS_REG									UINT8_C(0x69)
#define MM_MODULE_8_STATUS_REG									UINT8_C(0x68)
#define MM_MODULE_7_STATUS_REG									UINT8_C(0x67)
#define MM_MODULE_6_STATUS_REG									UINT8_C(0x66)
#define MM_MODULE_5_STATUS_REG									UINT8_C(0x65)
#define MM_MODULE_4_STATUS_REG									UINT8_C(0x64)
#define MM_MODULE_3_STATUS_REG									UINT8_C(0x63)
#define MM_MODULE_2_STATUS_REG									UINT8_C(0x62)
#define MM_MODULE_1_STATUS_REG									UINT8_C(0x61)

#define MM_MODULE_STATUS_SIZE									UINT8_C(0x01)
#define MM_MODULE_STATUS_ERROR									UINT8_C(0xFF)
#define MM_MODULE_STATUS_STATUS_MASK							UINT8_C(0x0F)
#define MM_MODULE_STATUS_STRIKE_MASK							UINT8_C(0xF0)
#define MM_MODULE_STATUS_STRIKE_POS								UINT8_C(4)
#define MM_MODULE_STATUS_DEFAULT								UINT8_C(0x00)

#define MM_MODULE_STATUS_STATUS_IDLE							UINT8_C(0x00)
#define MM_MODULE_STATUS_STATUS_STANDBY							UINT8_C(0x01)
#define MM_MODULE_STATUS_STATUS_PLAYING							UINT8_C(0x02)
#define MM_MODULE_STATUS_STATUS_COMPLETED						UINT8_C(0x03)
#define MM_MODULE_STATUS_STATUS_FAILED							UINT8_C(0x04)
#define MM_MODULE_STATUS_STATUS_TIMEOUT							UINT8_C(0x05)


// DUMMY_ADDR_4 default value (0x44)
#define MM_DUMMY_ADDR_4_REG										UINT8_C(0x60)
#define MM_DUMMY_ADDR_4_DEFAULT									UINT8_C(0x44)


#define MM_GAME_MOD_11_SUB_REG									UINT8_C(0x55)
#define MM_GAME_MOD_10_SUB_REG									UINT8_C(0x53)
#define MM_GAME_MOD_9_SUB_REG									UINT8_C(0x51)
#define MM_GAME_MOD_8_SUB_REG									UINT8_C(0x4F)
#define MM_GAME_MOD_7_SUB_REG									UINT8_C(0x4D)
#define MM_GAME_MOD_6_SUB_REG									UINT8_C(0x4B)
#define MM_GAME_MOD_5_SUB_REG									UINT8_C(0x49)
#define MM_GAME_MOD_4_SUB_REG									UINT8_C(0x47)
#define MM_GAME_MOD_3_SUB_REG									UINT8_C(0x45)
#define MM_GAME_MOD_2_SUB_REG									UINT8_C(0x43)
#define MM_GAME_MOD_1_SUB_REG									UINT8_C(0x41)

#define MM_GAME_MOD_SUB_SIZE									UINT8_C(0x02)
#define MM_GAME_MOD_SUB_DEFAULT									UINT8_C(0x00)
#define MM_GAME_MOD_SUB_3V3_MASK								UINT8_C(0x01)
#define MM_GAME_MOD_SUB_5V_MASK									UINT8_C(0x02)

// DUMMY_ADDR_3 default value (0x33)
#define MM_DUMMY_ADDR_3_REG										UINT8_C(0x40)
#define MM_DUMMY_ADDR_3_DEFAULT									UINT8_C(0x33)


// Max strikes
#define MM_MAX_STRIKES_REG										UINT8_C(0x3A)
#define MM_MAX_STRIKES_SIZE										UINT8_C(0x01)
#define MM_MAX_STRIKES_DEFAULT									UINT8_C(0x00)


// External RGB LED register
#define MM_EXTERNAL_RGB_LED_REG									UINT8_C(0x37)
#define MM_EXTERNAL_RGB_LED_SIZE								UINT8_C(0x03)
#define MM_EXTERNAL_RGB_LED_DEFAULT								UINT8_C(0x00)
#define MM_EXTERNAL_RGB_LED_BLUE_REG							UINT8_C(0x39)
#define MM_EXTERNAL_RGB_LED_GREEN_REG							UINT8_C(0x38)
#define MM_EXTERNAL_RGB_LED_RED_REG								UINT8_C(0x37)

#define MM_EXTERNAL_RGB_LED_DIFF_REG							UINT8_C(0x36)
#define MM_EXTERNAL_RGB_LED_DIFF_SIZE							UINT8_C(0x01)
#define MM_EXTERNAL_RGB_LED_DIFF_DEFAULT						UINT8_C(0x00)


// Seven segment display time register (defualt 0x00)
#define MM_SS_TIME_REG											UINT8_C(0x33)
#define MM_SS_TIME_SIZE											UINT8_C(0x03)
#define MM_SS_TIME_DEFAULT										UINT8_C(0x00)

#define MM_SS_TIME_M_REG										UINT8_C(0x35)
#define MM_SS_TIME_M_SIZE										UINT8_C(0x01)

#define MM_SS_TIME_S_REG										UINT8_C(0x34)
#define MM_SS_TIME_S_SIZE										UINT8_C(0x01)
#define MM_SS_TIME_S_POS										UINT8_C(2)
#define MM_SS_TIME_S_MASK										UINT8_C(0xFC)

#define MM_SS_TIME_MS_MSB_MASK									UINT8_C(0x03)
#define MM_SS_TIME_MS_LSB_REG									UINT8_C(0x33)
#define MM_SS_TIME_MS_SIZE										UINT8_C(0x02)

//timer active register
#define MM_SS_TIME_STATUS_REG									UINT8_C(0x32)
#define MM_SS_TIME_STATUS_SIZE									UINT8_C(0x01)
#define MM_SS_TIME_STATUS_DEFAULT								UINT8_C(0x00)
#define MM_SS_TIME_STATUS_ACT_MASK								UINT8_C(0x01)
#define MM_SS_TIME_STATUS_ACTIVE								UINT8_C(0x01)
//timer display register
#define MM_SS_TIME_STATUS_DISPLAY_MASK							UINT8_C(0x02)
#define MM_SS_TIME_STATUS_DISPLAY_ACTIVE						UINT8_C(0x02)
#define MM_SS_TIME_STATUS_MASK 									(MM_SS_TIME_STATUS_ACT_MASK | MM_SS_TIME_STATUS_DISPLAY_MASK)


// DUMMY_ADDR_2 default value (0x22)
#define MM_DUMMY_ADDR_2_REG										UINT8_C(0x30)
#define MM_DUMMY_ADDR_2_DEFAULT									UINT8_C(0x22)

// GAME MODULE 11 ID default value (0x00)
#define MM_GAME_MOD_11_ID_REG									UINT8_C(0x25)
#define MM_GAME_MOD_10_ID_REG									UINT8_C(0x23)
#define MM_GAME_MOD_9_ID_REG									UINT8_C(0x21)
#define MM_GAME_MOD_8_ID_REG									UINT8_C(0x1F)
#define MM_GAME_MOD_7_ID_REG									UINT8_C(0x1D)
#define MM_GAME_MOD_6_ID_REG									UINT8_C(0x1B)
#define MM_GAME_MOD_5_ID_REG									UINT8_C(0x19)
#define MM_GAME_MOD_4_ID_REG									UINT8_C(0x17)
#define MM_GAME_MOD_3_ID_REG									UINT8_C(0x15)
#define MM_GAME_MOD_2_ID_REG									UINT8_C(0x13)
#define MM_GAME_MOD_1_ID_REG									UINT8_C(0x11)

#define MM_GAME_MOD_ID_SIZE										UINT8_C(0x02)
#define MM_GAME_MOD_ID_DEFAULT									UINT8_C(0x00)
#define MM_GAME_MOD_ID_ERROR									UINT16_C(0xFFFF)


// DUMMY_ADDR_1 default value (0x11)
#define MM_DUMMY_ADDR_1_REG										UINT8_C(0x10)
#define MM_DUMMY_ADDR_1_DEFAULT									UINT8_C(0x11)

// ACTIVE GAME MODULES MASK (connected modules 1-11 from LSB to MSB)
#define MM_CONN_MOD_REG											UINT8_C(0x0E)
#define MM_CONN_MOD_DEFAULT										UINT8_C(0x00)
#define MM_CONN_MOD_SIZE										UINT8_C(0x02)


// 5V POWER RAIL MASK (enabled modules 1-11 from LSB to MSB)
#define MM_POWER_5V_REG											UINT8_C(0x0C)
#define MM_POWER_5V_DEFAULT										UINT8_C(0x00)
#define MM_POWER_5V_SIZE										UINT8_C(0x02)
#define MM_POWER_5V_RAIL_1_2_MASK								UINT16_C(0x0003)
#define MM_POWER_5V_RAIL_3_4_5_MASK								UINT16_C(0x001C)
#define MM_POWER_5V_RAIL_6_7_8_MASK								UINT16_C(0x00E0)
#define MM_POWER_5V_RAIL_9_10_11_MASK							UINT16_C(0x0700)

// 3V3 POWER RAIL MASK (enabled modules 1-11 from LSB to MSB)
#define MM_POWER_3V3_REG										UINT8_C(0x0A)
#define MM_POWER_3V3_SIZE										UINT8_C(0x02)
#define MM_POWER_3V3_DEFAULT									UINT8_C(0x00)
#define MM_POWER_3V3_RAIL_3_4_5_MASK							UINT16_C(0x001C)
#define MM_POWER_3V3_RAIL_6_7_8_MASK							UINT16_C(0x00E0)
#define MM_POWER_3V3_RAIL_9_10_11_MASK							UINT16_C(0x0700)

// START TIME register
#define MM_START_TIME_REG										UINT8_C(0x07)
#define MM_START_TIME_SIZE										UINT8_C(0x02)

#define MM_START_TIME_M_REG										UINT8_C(0x08)
#define MM_START_TIME_M_SIZE									UINT8_C(0x01)
#define MM_START_TIME_M_DEFAULT									UINT8_C(0x00)

#define MM_START_TIME_S_REG										UINT8_C(0x07)
#define MM_START_TIME_S_SIZE									UINT8_C(0x01)
#define MM_START_TIME_S_DEFAULT									UINT8_C(0x00)
#define MM_START_TIME_S_MASK									UINT8_C(0x3F)

//LEVEL
#define MM_LEVEL_REG											UINT8_C(0x05)
#define MM_LEVEL_SIZE											UINT8_C(0x02)
#define MM_LEVEL_DEFAULT										UINT8_C(0x00)


//GAME STATUS
#define MM_GAME_STATUS_REG										UINT8_C(0x04)
#define MM_GAME_STATUS_STRIKE_MASK								UINT8_C(0xF0)
#define MM_GAME_STATUS_STRIKE_DEFAULT							UINT8_C(0x00)
#define MM_GAME_STATUS_SIZE										UINT8_C(0x01)


#define MM_GAME_STATUS_STATUS_MASK								UINT8_C(0x0F)
#define MM_GAME_STATUS_STATUS_IDLE								UINT8_C(0x00)
#define MM_GAME_STATUS_STATUS_STANDBY							UINT8_C(0x01)
#define MM_GAME_STATUS_STATUS_PLAYING							UINT8_C(0x02)
#define MM_GAME_STATUS_STATUS_COMPLETED							UINT8_C(0x03)
#define MM_GAME_STATUS_STATUS_TIMEOUT							UINT8_C(0x04)
#define MM_GAME_STATUS_STATUS_DEFAULT							MM_GAME_STATUS_STATUS_IDLE


//ERROR CODES
#define MM_ERR_CODE_REG											UINT8_C(0x03)
#define MM_ERR_CODE_MASK										UINT8_C(0x38)	//TODO TEMP ERR CODE
#define MM_ERR_CODE_SIZE										UINT8_C(0x01)


#define MM_GAME_ID_REG											UINT8_C(0x01)
#define MM_GAME_ID_SIZE											UINT8_C(0x02)
#define MM_GAME_ID_DEFAULT										UINT8_C(0x00)


#define MM_DEV_ADDR_REG											UINT8_C(0x00)
#define MM_DEV_ADDR_SIZE										UINT8_C(0x01)
#define MM_DEV_ADDR_DEFAULT											UINT8_C(0x00)


/*****************************************
 * GAME MODULE DEFINES
 ****************************************/

// DUMMY_ADDR_5 default value (0x55)
#define GM_DUMMY_ADDR_5_REG										UINT8_C(0x70)
#define GM_DUMMY_ADDR_5_DEFAULT									UINT8_C(0x55)

// DUMMY_ADDR_4 default value (0x44)
#define GM_DUMMY_ADDR_4_REG										UINT8_C(0x60)
#define GM_DUMMY_ADDR_4_DEFAULT									UINT8_C(0x44)

// DUMMY_ADDR_3 default value (0x33)
#define GM_DUMMY_ADDR_3_REG										UINT8_C(0x50)
#define GM_DUMMY_ADDR_3_DEFAULT									UINT8_C(0x33)

// DUMMY_ADDR_1 default value (0x11)
#define GM_DUMMY_ADDR_2_REG										UINT8_C(0x40)
#define GM_DUMMY_ADDR_2_DEFAULT									UINT8_C(0x22)

// DUMMY_ADDR_1 default value (0x11)
#define GM_DUMMY_ADDR_1_REG										UINT8_C(0x30)
#define GM_DUMMY_ADDR_1_DEFAULT									UINT8_C(0x11)

#define GM_DUMMY_ADDR_SIZE										UINT8_C(0x01)

// Max strikes
#define GM_MAX_STRIKES_REG										UINT8_C(0x24)
#define GM_MAX_STRIKES_SIZE										UINT8_C(0x01)
#define GM_MAX_STRIKES_DEFAULT									UINT8_C(0x00)


// External RGB LED register
#define GM_EXTERNAL_RGB_LED_REG									UINT8_C(0x20)
#define GM_EXTERNAL_RGB_LED_SIZE								UINT8_C(0x03)
#define GM_EXTERNAL_RGB_LED_DEFAULT								UINT8_C(0x00)
// External RGB LED difficulty register
#define GM_EXTERNAL_RGB_LED_DIFF_REG							UINT8_C(0x23)
#define GM_EXTERNAL_RGB_LED_DIFF_SIZE							UINT8_C(0x01)
#define GM_EXTERNAL_RGB_LED_DIFF_DEFAULT						UINT8_C(0x00)
// External RGB LED color blue register
#define GM_EXTERNAL_RGB_LED_BLUE_REG							UINT8_C(0x22)
#define GM_EXTERNAL_RGB_LED_BLUE_SIZE							UINT8_C(0x01)
// External RGB LED color green register
#define GM_EXTERNAL_RGB_LED_GREEN_REG							UINT8_C(0x21)
#define GM_EXTERNAL_RGB_LED_GREEN_SIZE							UINT8_C(0x01)
// External RGB LED color red register
#define GM_EXTERNAL_RGB_LED_RED_REG								UINT8_C(0x20)
#define GM_EXTERNAL_RGB_LED_RED_SIZE							UINT8_C(0x01)



#define GM_SS_TIME_REG											UINT8_C(0x1C)
#define GM_SS_TIME_SIZE											UINT8_C(0x04)
#define GM_SS_TIME_DEFAULT										UINT8_C(0x00)

#define GM_SS_TIME_M_REG										UINT8_C(0x1F)
#define GM_SS_TIME_M_SIZE										UINT8_C(0x01)

#define GM_SS_TIME_S_REG										UINT8_C(0x1E)
#define GM_SS_TIME_S_SIZE										UINT8_C(0x01)
#define GM_SS_TIME_S_MASK										UINT8_C(0xFC)
#define GM_SS_TIME_S_POS										UINT8_C(2)

#define GM_SS_TIME_MS_MSB_REG									UINT8_C(0x1E)
#define GM_SS_TIME_MS_MSB_MASK									UINT8_C(0x03)

#define GM_SS_TIME_MS_LSB_REG									UINT8_C(0x1D)
#define GM_SS_TIME_MS_SIZE										UINT8_C(0x02)

//timer active register
#define GM_SS_TIME_STATUS_REG									UINT8_C(0x1C)
#define GM_SS_TIME_STATUS_SIZE									UINT8_C(0x01)
#define GM_SS_TIME_STATUS_DEFAULT								UINT8_C(0x00)

//timer active register
#define GM_SS_TIME_STATUS_ACTIVE_MASK							UINT8_C(0x01)
#define GM_SS_TIME_STATUS_ACTIVE								UINT8_C(0x01)

//timer display register
#define GM_SS_TIME_STATUS_DISPLAY_MASK							UINT8_C(0x02)
#define GM_SS_TIME_STATUS_DISPLAY_ACTIVE						UINT8_C(0x02)


// START TIME register
#define GM_START_TIME_REG										UINT8_C(0x1A)
#define GM_START_TIME_SIZE										UINT8_C(0x02)
#define GM_START_TIME_DEFAULT									UINT8_C(0x00)

#define GM_START_TIME_M_REG										UINT8_C(0x1B)
#define GM_START_TIME_M_SIZE									UINT8_C(0x01)

#define GM_START_TIME_S_REG										UINT8_C(0x1A)
#define GM_START_TIME_S_SIZE									UINT8_C(0x01)
#define GM_START_TIME_S_MASK									UINT8_C(0x3F)


//LEVEL
#define GM_LEVEL_REG											UINT8_C(0x18)
#define GM_LEVEL_SIZE											UINT8_C(0x02)
#define GM_LEVEL_DEFAULT										UINT8_C(0x00)


//DIFFICULTY
#define GM_GAME_MOD_DIFF_REG									UINT8_C(0x16)
#define GM_GAME_MOD_DIFF_SIZE									UINT8_C(0x02)
#define GM_GAME_MOD_DIFF_DEFAULT								UINT8_C(0x00)


//SUBSCRIBTIONS
#define GM_GAME_MOD_SUB_REG										UINT8_C(0x15)
#define GM_GAME_MOD_SUB_SIZE									UINT8_C(0x01)
#define GM_GAME_MOD_SUB_DEFAULT									UINT8_C(0x00)
#define GM_GAME_MOD_SUB_SS_TIME_MASK							UINT8_C(0x01)


//MODULE STATUS
#define GM_MODULE_STATUS_REG									UINT8_C(0x05)
#define GM_MODULE_STATUS_SIZE									UINT8_C(0x01)
#define GM_MODULE_STATUS_DEFAULT								UINT8_C(0x00)

#define GM_MODULE_STATUS_STRIKE_MASK							UINT8_C(0xF0)
#define GM_MODULE_STATUS_STRIKE_POS								UINT8_C(4)

#define GM_MODULE_STATUS_STATUS_MASK							UINT8_C(0x0F)
#define GM_MODULE_STATUS_STATUS_IDLE							UINT8_C(0x00)
#define GM_MODULE_STATUS_STATUS_STANDBY							UINT8_C(0x01)
#define GM_MODULE_STATUS_STATUS_PLAYING							UINT8_C(0x02)
#define GM_MODULE_STATUS_STATUS_COMPLETED						UINT8_C(0x03)
#define GM_MODULE_STATUS_STATUS_FAILED							UINT8_C(0x04)
#define GM_MODULE_STATUS_STATUS_TIMEOUT							UINT8_C(0x05)


//GAME STATUS
#define GM_GAME_STATUS_REG										UINT8_C(0x04)
#define GM_GAME_STATUS_SIZE										UINT8_C(0x01)
#define GM_GAME_STATUS_STATUS_MASK								UINT8_C(0x0F)
#define GM_GAME_STATUS_STRIKE_MASK								UINT8_C(0xF0)
#define GM_GAME_STATUS_STRIKE_POS								UINT8_C(4)
#define GM_GAME_STATUS_STRIKE_DEFAULT							UINT8_C(0x00)

#define GM_GAME_STATUS_STATUS_IDLE								UINT8_C(0x00)
#define GM_GAME_STATUS_STATUS_STANDBY							UINT8_C(0x01)
#define GM_GAME_STATUS_STATUS_PLAYING							UINT8_C(0x02)
#define GM_GAME_STATUS_STATUS_COMPLETED							UINT8_C(0x03)
#define GM_GAME_STATUS_STATUS_TIMEOUT							UINT8_C(0x04)
#define GM_GAME_STATUS_STATUS_DEFAULT							GM_GAME_STATUS_STATUS_IDLE


//ERROR CODES
#define GM_ERR_CODE_REG											UINT8_C(0x03)
#define GM_ERR_CODE_MASK										UINT8_C(0x38)	//TODO TEMP ERR CODE
#define GM_ERR_CODE_SIZE										UINT8_C(0x01)


#define GM_GAME_ID_REG											UINT8_C(0x01)
#define GM_GAME_ID_SIZE											UINT8_C(0x02)
#define GM_GAME_ID_DEFAULT										UINT8_C(0x00)


#define GM_DEV_ADDR_REG											UINT8_C(0x00)
#define GM_DEV_ADDR_SIZE										UINT8_C(0x01)
#define GM_DEV_ADDR_DEFAULT										UINT8_C(0x00)



/*****************************************
 * HEADER FRAME DEFINES
 ****************************************/
#define HEADER_FRAME_REG										UINT8_C(0x00)
#define HEADER_FRAME_SIZE										UINT8_C(0x08)


#define DATA_SIZE_MSB_REG										UINT8_C(0x07)
#define DATA_SIZE_LSB_REG										UINT8_C(0x06)
#define DATA_SIZE_SIZE											UINT8_C(0x02)

#define W_TO_R_FROM_ADDR_REG									UINT8_C(0x05)
#define W_TO_R_FROM_ADDR_SIZE									UINT8_C(0x01)

#define RW_ADDR_REG												UINT8_C(0x04)
#define RW_ADDR_SIZE											UINT8_C(0x01)

//Read Write Info
#define RW_INFO_REG												UINT8_C(0x03)
#define RW_DRDY_SIZE											UINT8_C(0x01)
#define RW_SET_READ												UINT8_C(0x00)
#define RW_SET_WRITE											UINT8_C(0x01)
#define RW_MASK													UINT8_C(0x01)
#define DRDY_RDY												UINT8_C(0x02)
#define DRDY_NOT_RDY											UINT8_C(0x00)
#define DRDY_MASK												UINT8_C(0x02)
#define MSTR_DATA												UINT8_C(0x04)
#define MSTR_DATA_MASK											UINT8_C(0x04)

#define HF_GAME_ID_MSB											UINT8_C(0x02)
#define HF_GAME_ID_LSB											UINT8_C(0x01)
#define HF_GAME_ID_SIZE											UINT8_C(0x02)

//Header Frame Device Address
#define HF_DEV_ADDR_REG											UINT8_C(0x00)
#define HF_DEV_ADDR_SIZE										UINT8_C(0x01)


/*********************************************
 * GLOBAL TYPEDEF
 ********************************************/

typedef enum
{
	GAME_STATUS_IDLE		= MM_MODULE_STATUS_STATUS_IDLE,
	GAME_STATUS_STANDBY		= MM_MODULE_STATUS_STATUS_STANDBY,
	GAME_STATUS_START		= MM_MODULE_STATUS_STATUS_PLAYING,
	GAME_STATUS_COMPLETED	= MM_MODULE_STATUS_STATUS_COMPLETED,
	GAME_STATUS_FAILED		= MM_MODULE_STATUS_STATUS_FAILED,
	GAME_STATUS_TIMEOUT		= MM_MODULE_STATUS_STATUS_TIMEOUT
}GAME_STATUS_t;

#endif /* INC_GENERAL_SETTINGS_H_ */
