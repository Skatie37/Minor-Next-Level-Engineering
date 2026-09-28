/*
 * general_settings.h
 *
 *  Created on: 19 sep 2026
 *      Author: A_Wil
 */

#ifndef INC_GENERAL_SETTINGS_H_
#define INC_GENERAL_SETTINGS_H_

#include <main.h>


typedef struct __attribute__((packed))
{
	/************************************************************
	 * IF YOU MAKE CHANGES HERE, AGJUST THE MODULE DEFINES
	 ***********************************************************/

	//BYTE 0 (0x00)
	uint8_t DEV_ADDR;

	//BYTE 1 (0x01)
	uint8_t MODULE_ID;

	//BYTE 2 (0x02)
	uint8_t ERR_CODE;

	//BYTE 3 (0x03)
	uint8_t GAME_STATUS;

	//BYTE 4 - 15 (0x03 - 0x0F)
	uint8_t RESERVED1[12];

	//BYTE 16 (0x10)
	uint8_t DUMMY_ADDR_1;

	//BYTE 17 - 31 (0x11 - 0x1F)
	uint8_t RESERVED2[15];

	//BYTE 32 (0x20)
	uint8_t DUMMY_ADDR_2;

	//BYTE 33 - 47 (0x21 - 0x2F)
	uint8_t RESERVED3[15];

	//BYTE 48 (0x30)
	uint8_t DUMMY_ADDR_3;

	//BYTE 49 - 63 (0x31 - 0x3F)
	uint8_t RESERVED4[15];

	//BYTE 64 (0x40)
	uint8_t DUMMY_ADDR_4;

	//BYTE 33 - 47 (0x41 - 0x4F)
	uint8_t RESERVED5[15];

	//BYTE 80 (0x50)
	uint8_t DUMMY_ADDR_5;


}Data_Structure_TypeDef;

typedef struct
{
	/************************************************************
	 * IF YOU MAKE CHANGES HERE, AGJUST THE HEADER FRAME DEFINES
	 ***********************************************************/

	//BYTE 0
	uint8_t Device_address;

	//BYTE 2
	uint8_t RW_DRDY;

	//BYTE 3
	uint8_t ReadWriteAddr;

	//BYTE 4
	uint8_t WriteToReadFromAddr;

	//BYTE 5
	uint8_t DataSizeLSB;

	//BYTE 6
	uint8_t DataSizeMSB;




}Header_Frame_TypeDef;

/*****************************************
 * GAME SETTINGS
 ****************************************/
#define MAX_GAME_MODULES									UINT8_C(0x0B)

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
 * MODULE DEFINES
 ****************************************/
#define MODULE_DATA_STRUCT_SIZE								0xFF

//#define MODULE_ID_REG										0x00
#define ERR_CODE_REG										0x01
#define GAME_STATUS_REG										0x02


#define DUMMY_ADDR_1_REG									UINT8_C(0x10)
#define DUMMY_ADDR_2_REG									UINT8_C(0x20)
#define DUMMY_ADDR_3_REG									UINT8_C(0x30)
#define DUMMY_ADDR_4_REG									UINT8_C(0x40)
#define DUMMY_ADDR_5_REG									UINT8_C(0x50)




/*****************************************
 * HEADER FRAME DEFINES
 ****************************************/
#define HEADER_FRAME_REG									UINT8_C(0x00)
#define HEADER_FRAME_SIZE									UINT8_C(0x06)

#define DEV_ADDR_REG										UINT8_C(0x00)

//Read Write Info
#define RW_INFO_REG											UINT8_C(0x01)
#define RW_DRDY_SIZE										UINT8_C(0x01)
#define RW_SET_READ											UINT8_C(0x00)
#define RW_SET_WRITE										UINT8_C(0x01)
#define RW_MASK												UINT8_C(0x01)
#define DRDY_RDY											UINT8_C(0x02)
#define DRDY_NOT_RDY										UINT8_C(0x00)
#define DRDY_MASK											UINT8_C(0x02)
#define MSTR_DATA											UINT8_C(0x04)
#define MSTR_DATA_MASK										UINT8_C(0x04)


#define RW_ADDR_REG											UINT8_C(0x02)

#define W_TO_R_FROM_ADDR_REG								UINT8_C(0x03)

#define DATA_SIZE_LSB_REG									UINT8_C(0x04)
#define DATA_SIZE_MSB_REG									UINT8_C(0x05)



#endif /* INC_GENERAL_SETTINGS_H_ */
