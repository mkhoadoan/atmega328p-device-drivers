#ifndef _TIMER_H_
#define _TIMER_H_

#include <avr/io.h>
#include <stdint.h>
#include "interrupts.h"

typedef enum{
    TMR0_MODE_NORMAL = 0,
    TMR0_MODE_CTC,
    TMR0_MODE_FAST_PWM, 
    TMR0_MODE_PHASE_CORRECT_PWM
} TMR0_Mode_t;

typedef enum{
    TMR0_NO_CLOCK = 0,
    TMR0_PRESCALER_1, 
    TMR0_PRESCALER_8,
    TMR0_PRESCALER_64, 
    TMR0_PRESCALER_256,
    TMR0_PRESCALER_1024,
    TMR0_EXT_FALLING, 
    TMR0_EXT_RAISING
} TMR0_Prescaler_t;

typedef enum{
    TMR1_MODE_NORMAL = 0,
    TMR1_MODE_CTC_OCR1A,
    TMR1_MODE_FAST_PWM_8BIT,
    TMR1_MODE_FAST_PWM_9BIT,
    TMR1_MODE_FAST_PWM_10BIT,
    TMR1_MODE_PHASE_CORRECT_PWM_8BIT,
    TMR1_MODE_PHASE_CORRECT_PWM_9BIT,
    TMR1_MODE_PHASE_CORRECT_PWM_10BIT,
    TMR1_MODE_FAST_PWM_ICR1,
    TMR1_MODE_FAST_PWM_OCR1A
} TMR1_Mode_t;

typedef enum{
    TMR1_PRESCALE_NONE = 0,
    TMR1_PRESCALE_8,      
    TMR1_PRESCALE_64,     
    TMR1_PRESCALE_256,    
    TMR1_PRESCALE_1024 
} TMR1_Prescaler_t;

typedef enum{
    TMR2_MODE_NORMAL = 0,
    TMR2_MODE_CTC,
    TMR2_MODE_FAST_PWM,
    TMR2_MODE_PHASE_CORRECT_PWM
} TMR2_Mode_t;

typedef enum{
    TMR2_PRESCALE_NONE = 0,
    TMR2_PRESCALE_8,
    TMR2_PRESCALE_32,     
    TMR2_PRESCALE_64,    
    TMR2_PRESCALE_128,    
    TMR2_PRESCALE_256,   
    TMR2_PRESCALE_1024   
} TMR2_Prescaler_t;

/*
    TIMER0 FUNCTIONAL FUNCTIONS
*/

void HAL_TIMER0_INIT(TMR0_Mode_t TMRModex, TMR0_Prescaler_t TMRPrescalerx);
void HAL_TIMER0_SET_COMPARE_A(uint8_t value);
void HAL_TIMER0_SET_COMPARE_B(uint8_t value);
void HAL_TIMER0_Register_Callback(void (*Callback_Function_t)(void));

/*
    TIMER1 FUNCTIONAL FUNCTIONS
*/
void HAL_TIMER1_INIT(TMR1_Mode_t TMRModex, TMR1_Prescaler_t TMRPrescalerx);
void HAL_TIMER1_SET_COMPARE_A(uint16_t value);
void HAL_TIMER1_SET_COMPARE_B(uint16_t value);
void HAL_TIMER1_Register_Callback(void (*Callback_Function_t)(void));

/*
    TIMER2 FUNCTIONAL FUNCTIONS
*/
void HAL_TIMER2_INIT(TMR2_Mode_t TMRModex, TMR2_Prescaler_t TMRPrescalerx);
void HAL_TIMER2_SET_COMPARE_A(uint8_t value);
void HAL_TIMER2_SET_COMPARE_B(uint8_t value);
void HAL_TIMER2_Register_Callback(void (*Callback_Function_t)(void));

#endif