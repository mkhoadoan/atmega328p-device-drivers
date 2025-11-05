
#ifndef _I2C_H_
#define _I2C_H_

#include <avr/io.h>
#include "interrupts.h"
#include "gpio.h"
#include <stdbool.h>
#include <stdint.h>

/*
    This driver supports SINGLE MASTER - MULTIPLE SLAVES
*/

void HAL_TWI_MASTER_INIT(uint32_t scl_frequency, uint8_t device_addr);
void HAL_TWI_SLAVE_INIT(uint32_t scl_frequency, uint8_t device_addr);

/* MASTER Tx*/
void HAL_TWI_MASTER_Tx(uint8_t slave_addr, uint8_t data);

/*Master Rx*/
void HAL_TWI_MASTER_Rx(uint8_t slave_addr);

/*Slave Tx*/
void HAL_TWI_Slave_Tx(uint8_t data);

/*Slave Rx*/
void HAL_TWI_Slave_Rx(void);

void HAL_TWI_IRQ_Handler();

uint8_t HAL_TWI_GetRxData();

void HAL_TWI_Register_TxCpltCallback(TWI_Callback_t Callback_Function_t);
void HAL_TWI_Register_RxCpltCallback(TWI_Callback_t Callback_Function_t);


#endif