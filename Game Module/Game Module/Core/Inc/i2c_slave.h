/*
 * i2c.h
 *
 *  Created on: 7 sep 2026
 *      Author: A_Wil
 */

#ifndef INC_I2C_SLAVE_H_
#define INC_I2C_SLAVE_H_


#include "main.h"

typedef enum
{
	MASTER_FIRST_TRIG				= 0,
	MASTER_SECOND_TRIG,
	SLAVE_FIRST_TRIG,
	SLAVE_SECOND_TRIG,
	SLAVE_THIRD_TRIG,
}I2C_MODE_TypeDef;

void i2c_init(void);
ErrorStatus i2c_read_IT(uint8_t ReadAddr, uint8_t WriteToAddr, uint16_t RxSize);
ErrorStatus i2c_write_IT(uint8_t WriteAddr, uint8_t ReadFromAddr, uint16_t TxSize);

#endif /* INC_I2C_SLAVE_H_ */
