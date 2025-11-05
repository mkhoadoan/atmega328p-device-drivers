#include "gpio.h"

void HAL_GPIO_INIT(volatile uint8_t* DDRx, volatile uint8_t* PORTx, uint8_t PIN_NUM, gpio_mode_t MODEx){
    switch (MODEx)
    {
    case GPIO_OUTPUT:
        *DDRx  |=  (1 << PIN_NUM);   // Set I/O direction
        break;
    case GPIO_INPUT:
        *DDRx  &= ~(1 << PIN_NUM);
        *PORTx &= ~(1 << PIN_NUM);  // Disable pull-up resistors
        break;
    case GPIO_INPUT_PULLUP:
        *DDRx  &= ~(1 << PIN_NUM);
        *PORTx |=  (1 << PIN_NUM); // Enable pull-up resistors
        break;
    }
}

void HAL_GPIO_WRITE_TO_PIN(volatile uint8_t* PORTx, uint8_t PIN_NUM, gpio_state_t PINx_STATE){
    switch (PINx_STATE){
        
        case GPIO_LOW:
            *PORTx &= ~(1 << PIN_NUM);
        break; 
        
        case GPIO_HIGH:
            *PORTx |= (1 << PIN_NUM);
        break;
    }
}

void HAL_GPIO_WRITE_TO_PORT(volatile uint8_t *PORTx, uint8_t value){
    *PORTx = value;
}

gpio_state_t HAL_GPIO_READ_FROM_PIN(volatile uint8_t* PINPx, uint8_t PIN_NUM){

    if( (*PINPx & (1<<PIN_NUM)) ) return GPIO_HIGH;
    else return GPIO_LOW;
    
}
