#ifndef _EXTERNAL_INTERRUPT_H_
#define _EXTERNAL_INTERRUPT_H_

#include <avr/io.h>
#include <stdint.h>
#include "interrupts.h"

/*
    EXTERNAL INTERRUPT HANDLERS
    INT0 - PIN PD2
    INT1 - PIN PD3
*/

typedef enum{
    INT_LOW_LEVEL = 0,
    INT_LOGIC_CHANGE,
    INT_FALLING_EDGE,
    INT_RISING_EDGE
} ext_int_mode_t;

void HAL_EXT_INT0_INIT();
void HAL_EXT_INT1_INIT();

void HAL_EXT_INT0_Register_Callback(void (*Callback_Function_t)(void));
void HAL_EXT_INT1_Register_Callback(void (*Callback_Function_t)(void));

void HAL_PCINT0_INIT(uint8_t pin_mask);
void HAL_PCINT0_Register_Callback(void(*Callback_Fuction_t)(void));

void HAL_PCINT1_INIT(uint8_t pin_mask);
void HAL_PCINT1_Register_Callback(void(*Callback_Fuction_t)(void));

void HAL_PCINT2_INIT(uint8_t pin_mask);
void HAL_PCINT2_Register_Callback(void(*Callback_Fuction_t)(void));


#endif