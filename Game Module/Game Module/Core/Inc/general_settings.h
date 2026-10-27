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

	//BYTE 1 (0x01)
	uint8_t GAME_ID_LSB;

	//BYTE 2 (0x02)
	uint8_t GAME_ID_MSB;

	//BYTE 3 (0x03)
	uint8_t ERR_CODE;

	//BYTE 4 (0x04)
	uint8_t GAME_STATUS;

	//BYTE 5-13 (0x05 - 0x0D)
	uint8_t RESERVED_1[8];

	//BYTE 14 (0x0E)
	uint8_t ACTV_MOD_LSB;

	//BYTE 15 (0x0F)
	uint8_t ACTV_MOD_MSB;

	//BYTE 16 (0x10)
	uint8_t DUMMY_ADDR_1;

	//BYTE 17 (0x11)
	uint8_t GAME_MOD_1_ID_LSB;

	//BYTE 18 (0x12)
	uint8_t GAME_MOD_1_ID_MSB;

	//BYTE 19 (0x13)
	uint8_t GAME_MOD_2_ID_LSB;

	//BYTE 20 (0x14)
	uint8_t GAME_MOD_2_ID_MSB;

	//BYTE 21 (0x15)
	uint8_t GAME_MOD_3_ID_LSB;

	//BYTE 22 (0x16)
	uint8_t GAME_MOD_3_ID_MSB;

	//BYTE 23 (0x17)
	uint8_t GAME_MOD_4_ID_LSB;

	//BYTE 24 (0x18)
	uint8_t GAME_MOD_4_ID_MSB;

	//BYTE 25 (0x19)
	uint8_t GAME_MOD_5_ID_LSB;

	//BYTE 26 (0x1A)
	uint8_t GAME_MOD_5_ID_MSB;

	//BYTE 27 (0x1B)
	uint8_t GAME_MOD_6_ID_LSB;

	//BYTE 28 (0x1C)
	uint8_t GAME_MOD_6_ID_MSB;

	//BYTE 29 (0x1D)
	uint8_t GAME_MOD_7_ID_LSB;

	//BYTE 30 (0x1E)
	uint8_t GAME_MOD_7_ID_MSB;

	//BYTE 31 (0x1F)
	uint8_t GAME_MOD_8_ID_LSB;

	//BYTE 32 (0x20)
	uint8_t GAME_MOD_8_ID_MSB;

	//BYTE 33 (0x21)
	uint8_t GAME_MOD_9_ID_LSB;

	//BYTE 34 (0x22)
	uint8_t GAME_MOD_9_ID_MSB;

	//BYTE 35 (0x23)
	uint8_t GAME_MOD_10_ID_LSB;

	//BYTE 36 (0x24)
	uint8_t GAME_MOD_10_ID_MSB;

	//BYTE 37 (0x25)
	uint8_t GAME_MOD_11_ID_LSB;

	//BYTE 38 (0x26)
	uint8_t GAME_MOD_11_ID_MSB;

	//BYTE 39 - 31 (0x27 - 0x2F)
	uint8_t RESERVED_2[9];

	//BYTE 48 (0x30)
	uint8_t DUMMY_ADDR_3;

	//BYTE 49 - 63 (0x31 - 0x3F)
	uint8_t RESERVED_3[15];

	//BYTE 64 (0x40)
	uint8_t DUMMY_ADDR_4;

	//BYTE 65 - 79 (0x41 - 0x4F)
	uint8_t RESERVED_4[15];

	//BYTE 80 (0x50)
	uint8_t DUMMY_ADDR_5;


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

	//BYTE 1 (0x01)
	uint8_t GAME_ID_LSB;

	//BYTE 2 (0x02)
	uint8_t GAME_ID_MSB;

	//BYTE 3 (0x03)
	uint8_t ERR_CODE;

	//BYTE 4 (0x04)
	uint8_t GAME_STATUS;

	//BYTE 5-12 (0x05 - 0x0C)
	uint8_t RESERVED_1[8];

	//BYTE 13-15 (0x0D - 0x0F)
	uint8_t SS_TIME[3];

	//BYTE 16 (0x10)
	uint8_t DUMMY_ADDR_1;

	//BYTE 39 - 31 (0x27 - 0x2F)
	uint8_t RESERVED_2[15];

	//BYTE 48 (0x30)
	uint8_t DUMMY_ADDR_2;

	//BYTE 39 - 31 (0x27 - 0x2F)
	uint8_t RESERVED_3[15];

	//BYTE 48 (0x30)
	uint8_t DUMMY_ADDR_3;

	//BYTE 49 - 63 (0x31 - 0x3F)
	uint8_t RESERVED_4[15];

	//BYTE 64 (0x40)
	uint8_t DUMMY_ADDR_4;

	//BYTE 65 - 79 (0x41 - 0x4F)
	uint8_t RESERVED_5[15];

	//BYTE 80 (0x50)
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
#define MAX_GAME_MODULES									UINT8_C(0x0B)			//  11 modules

/*****************************************
 * MODULE POSITIONS
 ****************************************/
#define MAIN_MODULE_DEV_ADDR								UINT8_C(0x10)
#define MAIN_MODULE_DEV_ADDR_MASK							UINT16_C(0x0001)

#define GAME_MODULE_1_DEV_ADDR								UINT8_C(0x11)
#define GAME_MODULE_1_DEV_ADDR_MASK							UINT16_C(0x0002)
#define GAME_MODULE_2_DEV_ADDR								UINT8_C(0x12)
#define GAME_MODULE_2_DEV_ADDR_MASK							UINT16_C(0x0004)
#define GAME_MODULE_3_DEV_ADDR								UINT8_C(0x13)
#define GAME_MODULE_3_DEV_ADDR_MASK							UINT16_C(0x0008)
#define GAME_MODULE_4_DEV_ADDR								UINT8_C(0x14)
#define GAME_MODULE_4_DEV_ADDR_MASK							UINT16_C(0x0010)
#define GAME_MODULE_5_DEV_ADDR								UINT8_C(0x15)
#define GAME_MODULE_5_DEV_ADDR_MASK							UINT16_C(0x0020)
#define GAME_MODULE_6_DEV_ADDR								UINT8_C(0x16)
#define GAME_MODULE_6_DEV_ADDR_MASK							UINT16_C(0x0040)
#define GAME_MODULE_7_DEV_ADDR								UINT8_C(0x17)
#define GAME_MODULE_7_DEV_ADDR_MASK							UINT16_C(0x0080)
#define GAME_MODULE_8_DEV_ADDR								UINT8_C(0x18)
#define GAME_MODULE_8_DEV_ADDR_MASK							UINT16_C(0x0100)
#define GAME_MODULE_9_DEV_ADDR								UINT8_C(0x19)
#define GAME_MODULE_9_DEV_ADDR_MASK							UINT16_C(0x0200)
#define GAME_MODULE_10_DEV_ADDR								UINT8_C(0x1A)
#define GAME_MODULE_10_DEV_ADDR_MASK						UINT16_C(0x0400)
#define GAME_MODULE_11_DEV_ADDR								UINT8_C(0x1B)
#define GAME_MODULE_11_DEV_ADDR_MASK						UINT16_C(0x0800)


/*****************************************
 * MAIN MODULE DEFINES
 ****************************************/
#define MODULE_DATA_STRUCT_SIZE								0xFF

// DUMMY_ADDR_5 default value (0x55)
#define DUMMY_ADDR_5_REG									UINT8_C(0x50)
#define DUMMY_ADDR_5_SIZE									UINT8_C(0x01)

// DUMMY_ADDR_4 default value (0x44)
#define DUMMY_ADDR_4_REG									UINT8_C(0x40)
#define DUMMY_ADDR_4_SIZE									UINT8_C(0x01)

// DUMMY_ADDR_3 default value (0x33)
#define DUMMY_ADDR_3_REG									UINT8_C(0x30)
#define DUMMY_ADDR_3_SIZE									UINT8_C(0x01)

// GAME MODULE 11 ID default value (0x00)
#define GAME_MOD_11_ID_MSB_REG								UINT8_C(0x26)
#define GAME_MOD_11_ID_LSB_REG								UINT8_C(0x25)
#define GAME_MOD_11_ID_SIZE									UINT8_C(0x02)

// GAME MODULE 10 ID default value (0x00)
#define GAME_MOD_10_ID_MSB_REG								UINT8_C(0x24)
#define GAME_MOD_10_ID_LSB_REG								UINT8_C(0x23)
#define GAME_MOD_10_ID_SIZE									UINT8_C(0x02)

// GAME MODULE 9 ID default value (0x00)
#define GAME_MOD_9_ID_MSB_REG								UINT8_C(0x22)
#define GAME_MOD_9_ID_LSB_REG								UINT8_C(0x21)
#define GAME_MOD_9_ID_SIZE									UINT8_C(0x02)

// GAME MODULE 8 ID default value (0x00)
#define GAME_MOD_8_ID_MSB_REG								UINT8_C(0x20)
#define GAME_MOD_8_ID_LSB_REG								UINT8_C(0x1F)
#define GAME_MOD_8_ID_SIZE									UINT8_C(0x02)

// GAME MODULE 7 ID default value (0x00)
#define GAME_MOD_7_ID_MSB_REG								UINT8_C(0x1E)
#define GAME_MOD_7_ID_LSB_REG								UINT8_C(0x1D)
#define GAME_MOD_7_ID_SIZE									UINT8_C(0x02)

// GAME MODULE 6 ID default value (0x00)
#define GAME_MOD_6_ID_MSB_REG								UINT8_C(0x1C)
#define GAME_MOD_6_ID_LSB_REG								UINT8_C(0x1B)
#define GAME_MOD_6_ID_SIZE									UINT8_C(0x02)

// GAME MODULE 5 ID default value (0x00)
#define GAME_MOD_5_ID_MSB_REG								UINT8_C(0x1A)
#define GAME_MOD_5_ID_LSB_REG								UINT8_C(0x19)
#define GAME_MOD_5_ID_SIZE									UINT8_C(0x02)

// GAME MODULE 4 ID default value (0x00)
#define GAME_MOD_4_ID_MSB_REG								UINT8_C(0x18)
#define GAME_MOD_4_ID_LSB_REG								UINT8_C(0x17)
#define GAME_MOD_4_ID_SIZE									UINT8_C(0x02)

// GAME MODULE 3 ID default value (0x00)
#define GAME_MOD_3_ID_MSB_REG								UINT8_C(0x16)
#define GAME_MOD_3_ID_LSB_REG								UINT8_C(0x15)
#define GAME_MOD_3_ID_SIZE									UINT8_C(0x02)

// GAME MODULE 2 ID default value (0x00)
#define GAME_MOD_2_ID_MSB_REG								UINT8_C(0x14)
#define GAME_MOD_2_ID_LSB_REG								UINT8_C(0x13)
#define GAME_MOD_2_ID_SIZE									UINT8_C(0x02)

//TODO IMPLEMENT GAME MODULE 1-11 DEFAULT VALUES
// GAME MODULE 1 ID default value (0x00)
#define GAME_MOD_1_ID_MSB_REG								UINT8_C(0x12)
#define GAME_MOD_1_ID_LSB_REG								UINT8_C(0x11)
#define GAME_MOD_1_ID_SIZE									UINT8_C(0x02)


// DUMMY_ADDR_1 default value (0x11)
#define DUMMY_ADDR_1_REG									UINT8_C(0x10)
#define DUMMY_ADDR_1_SIZE									UINT8_C(0x01)


// ACTIVE GAME MODULES MASK
#define ACTV_MOD_MSB_REG									UINT8_C(0x0F)
#define ACTV_MOD_MSB_MASK									UINT8_C(0x07)
#define ACTV_MOD_LSB_REG									UINT8_C(0x0E)
#define ACTV_MOD_SIZE										UINT8_C(0x02)

//GAME STATUS
#define GAME_STATUS_REG										UINT8_C(0x04)
#define GAME_STATUS_MASK									UINT8_C(0x07)
#define GAME_STATUS_SIZE									UINT8_C(0x01)

//ERROR CODES
#define ERR_CODE_REG										UINT8_C(0x03)
#define ERR_CODE_MASK										UINT8_C(0x38)	//TODO TEMP ERR CODE
#define ERR_CODE_SIZE										UINT8_C(0x01)

#define GAME_ID_MSB											UINT8_C(0x02)
#define GAME_ID_LSB											UINT8_C(0x01)
#define GAME_ID_SIZE										UINT8_C(0x02)

#define DEV_ADDR_REG										UINT8_C(0x00)
#define DEV_ADDR_SIZE										UINT8_C(0x01)


/*****************************************
 * GAME MODULE DEFINES
 ****************************************/

//// DUMMY_ADDR_5 default value (0x55)
//#define DUMMY_ADDR_5_REG									UINT8_C(0x50)
//#define DUMMY_ADDR_5_SIZE									UINT8_C(0x01)
//
//// DUMMY_ADDR_4 default value (0x44)
//#define DUMMY_ADDR_4_REG									UINT8_C(0x40)
//#define DUMMY_ADDR_4_SIZE									UINT8_C(0x01)
//
//// DUMMY_ADDR_3 default value (0x33)
//#define DUMMY_ADDR_3_REG									UINT8_C(0x30)
//#define DUMMY_ADDR_3_SIZE									UINT8_C(0x01)

// DUMMY_ADDR_1 default value (0x11)
#define DUMMY_ADDR_2_REG									UINT8_C(0x20)
#define DUMMY_ADDR_3_SIZE									UINT8_C(0x01)

//// DUMMY_ADDR_1 default value (0x11)
//#define DUMMY_ADDR_1_REG									UINT8_C(0x10)
//#define DUMMY_ADDR_1_SIZE									UINT8_C(0x01)

#define SS_TIME_REG											UINT8_C(0x0D)
#define SS_TIME_SIZE										UINT8_C(0x03)

#define SS_TIME_M_REG										UINT8_C(0x0F)
#define SS_TIME_M_SIZE										UINT8_C(0x01)

#define SS_TIME_S_REG										UINT8_C(0x0E)
#define SS_TIME_S_SIZE										UINT8_C(0x01)

#define SS_TIME_MS_MSB_REG									UINT8_C(0x0E)
#define SS_TIME_MS_MSB_SIZE									UINT8_C(0x01)

#define SS_TIME_MS_LSB_REG									UINT8_C(0x0D)
#define SS_TIME_MS_LSB_SIZE									UINT8_C(0x01)

////GAME STATUS
//#define GAME_STATUS_REG										UINT8_C(0x04)
//#define GAME_STATUS_MASK									UINT8_C(0x07)
//#define GAME_STATUS_SIZE									UINT8_C(0x01)
//
////ERROR CODES
//#define ERR_CODE_REG										UINT8_C(0x03)
//#define ERR_CODE_MASK										UINT8_C(0x38)	//TODO TEMP ERR CODE
//#define ERR_CODE_SIZE										UINT8_C(0x01)
//
//#define GAME_ID_MSB											UINT8_C(0x02)
//#define GAME_ID_LSB											UINT8_C(0x01)
//#define GAME_ID_SIZE										UINT8_C(0x02)
//
//#define DEV_ADDR_REG										UINT8_C(0x00)
//#define DEV_ADDR_SIZE										UINT8_C(0x01)



/*****************************************
 * HEADER FRAME DEFINES
 ****************************************/
#define HEADER_FRAME_REG									UINT8_C(0x00)
#define HEADER_FRAME_SIZE									UINT8_C(0x08)


#define DATA_SIZE_MSB_REG									UINT8_C(0x07)
#define DATA_SIZE_LSB_REG									UINT8_C(0x06)
#define DATA_SIZE_SIZE										UINT8_C(0x02)

#define W_TO_R_FROM_ADDR_REG								UINT8_C(0x05)
#define W_TO_R_FROM_ADDR_SIZE								UINT8_C(0x01)

#define RW_ADDR_REG											UINT8_C(0x04)
#define RW_ADDR_SIZE										UINT8_C(0x01)

//Read Write Info
#define RW_INFO_REG											UINT8_C(0x03)
#define RW_DRDY_SIZE										UINT8_C(0x01)
#define RW_SET_READ											UINT8_C(0x00)
#define RW_SET_WRITE										UINT8_C(0x01)
#define RW_MASK												UINT8_C(0x01)
#define DRDY_RDY											UINT8_C(0x02)
#define DRDY_NOT_RDY										UINT8_C(0x00)
#define DRDY_MASK											UINT8_C(0x02)
#define MSTR_DATA											UINT8_C(0x04)
#define MSTR_DATA_MASK										UINT8_C(0x04)

#define HF_GAME_ID_MSB										UINT8_C(0x02)
#define HF_GAME_ID_LSB										UINT8_C(0x01)
#define HF_GAME_ID_SIZE										UINT8_C(0x02)

//Header Frame Device Address
#define HF_DEV_ADDR_REG										UINT8_C(0x00)
#define HF_DEV_ADDR_SIZE									UINT8_C(0x01)

#endif /* INC_GENERAL_SETTINGS_H_ */
