/*
    THIS LIBRARY HANDLES ALL INTERRUPT SOURCES ON THIS MICROCONTROLLER
    Designed by: khoad
    Version: 1.0.0
*/

#ifndef _INTERRUPTS_H_
#define _INTERRUPTS_H_

#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdint.h>

#define _F_CPU_ 16000000UL

#define TWI_STATUS (TWSR & 0xF8) //helper macro to check the I2C Bus code.

/*
    EXTERNAL INTERRUPT HANDLERS
    INT0 - PIN PD2
    INT1 - PIN PD3
*/

void HAL_EXT_INT0_Register_Callback(void (*Callback_Function_t)(void));
void HAL_EXT_INT1_Register_Callback(void (*Callback_Function_t)(void));

/*
    ON-CHANGE INTERRUPT HANDLERS
*/
void HAL_PCINT0_Register_Callback(void(*Callback_Fuction_t)(void));
void HAL_PCINT1_Register_Callback(void(*Callback_Fuction_t)(void));
void HAL_PCINT2_Register_Callback(void(*Callback_Fuction_t)(void));

/*
    ANALOG TO DIGITAL CONVERTER CHANNELS INTERRUPT HANDLERS
*/


/*
    TIMERS INTERRUPT HANDLERS
    @TIMER0 OVERFLOW AND COMPARE ISR HANDLER
    @TIMER1 OVERFLOW AND COMPARE ISR HANDLER
    @TIMER2 OVERFLOW AND COMPARE ISR HANDLER
*/

void HAL_TIM0_Register_Callback(void (*Callback_Function_t)(void));
void HAL_TIM1_Register_Callback(void (*Callback_Function_t)(void));
void HAL_TIM2_Register_Callback(void (*Callback_Function_t)(void));

/*
    UART Interrupt Handlers
*/

extern volatile uint8_t USART_Tx_DATA;
extern volatile uint8_t USART_Rx_DATA;

typedef void (*USART_Callback_t)(void);
void HAL_USART_Register_TxCplt_Callback(USART_Callback_t Callback_Function_t);
void HAL_USART_Register_RxCplt_Callback(USART_Callback_t Callback_Function_t);
void HAL_USART_Register_URDECplt_Callback(USART_Callback_t Callback_Function_t);

/*
    I2C INTERRUPT HANDLER: 
    1. I2C Master Transmitt mode
    2. I2C Master Receive mode
    3. I2C Slave Transmitt mode
    4. I2C Slave Receive mode

    @Note: these APIs implemented below are designed to handle an I2C bus who has a single master
    controls multiple slaves.
*/

typedef enum{
    I2C_IDLE = 0,
    I2C_MASTER_Tx,
    I2C_MASTER_Rx, 
    I2C_Slave_Tx, 
    I2C_Slave_Rx
} TWI_Mode_t;

extern volatile TWI_Mode_t TWI_MODE;
extern volatile uint8_t TWI_SLAVE_ADDR;
extern volatile uint8_t TWI_DATA;

typedef void (*TWI_Callback_t)(void);

void HAL_TWI_Register_TxCpltCallback(TWI_Callback_t Callback_Function_t);
void HAL_TWI_Register_RxCpltCallback(TWI_Callback_t Callback_Function_t);


#endif