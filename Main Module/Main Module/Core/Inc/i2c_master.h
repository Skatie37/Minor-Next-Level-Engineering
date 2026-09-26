/*
 * i2c.h
 *
 *  Created on: 7 sep 2026
 *      Author: A_Wil
 */

#ifndef INC_I2C_MASTER_H_
#define INC_I2C_MASTER_H_


#include "main.h"

ErrorStatus i2c_read_IT(uint8_t DevAddress, uint8_t ReadAddr, uint8_t WriteToAddr, uint16_t RxSize);
ErrorStatus i2c_write_IT(uint8_t DevAddress, uint8_t ReadAddr, uint8_t WriteToAddr, uint16_t RxSize);
ErrorStatus i2c_read(uint8_t DevAddress, uint8_t ReadAddr, uint8_t WriteToAddr, uint16_t RxSize);
ErrorStatus i2c_write(uint8_t DevAddress, uint8_t WriteAddr, uint8_t ReadFromAddr, uint16_t RxSize);

#endif /* INC_I2C_MASTER_H_ */
