#ifndef _GPIO_H_
#define _GPIO_H_

#include <avr/io.h>
#include <stdint.h>

#define ENABLE  0
#define DISABLE 1

typedef enum {
    GPIO_INPUT = 0,
    GPIO_OUTPUT,
    GPIO_INPUT_PULLUP
} gpio_mode_t;

typedef enum{
    GPIO_LOW = 0,
    GPIO_HIGH
} gpio_state_t;

// GPIO INIT

void HAL_GPIO_INIT(volatile uint8_t* DDRx, volatile uint8_t* PORTx, uint8_t PIN_NUM, gpio_mode_t MODEx);

// Output related

void HAL_GPIO_WRITE_TO_PIN(volatile uint8_t* PORTx, uint8_t PIN_NUM, gpio_state_t PINx_STATE);
void HAL_GPIO_WRITE_TO_PORT(volatile uint8_t *PORTx, uint8_t value);

inline void HAL_GPIO_TOGGLE(volatile uint8_t* PORTx, uint8_t PIN_NUM){
     *PORTx ^= (1 << PIN_NUM);
}

// Input related

inline uint8_t HAL_GPIO_READ_FROM_PORT(volatile uint8_t* PINx){
     return *PINx;
}

gpio_state_t HAL_GPIO_READ_FROM_PIN(volatile uint8_t* PINx, uint8_t PIN_NUM);

#endif