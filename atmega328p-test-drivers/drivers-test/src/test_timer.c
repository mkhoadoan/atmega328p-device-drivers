#include "timer.h"
#include "gpio.h"

#define OVERFLOW_TIME 61

volatile uint8_t ovf = 0;

// Define timer overflow interrupt handler function

void LED_Toggle(void){
    
    ovf++;

    if(ovf >= OVERFLOW_TIME){
        HAL_GPIO_TOGGLE(&PORTB, PIN0);
        ovf = 0;
    }
}

int main(void){

    HAL_GPIO_INIT(&DDRB, &PORTB, PIN0, GPIO_OUTPUT);
    HAL_TIMER0_INIT(TMR0_MODE_NORMAL, TMR0_PRESCALER_1024);

    HAL_TIM0_Register_Callback(LED_Toggle);

    while (1)
    {
        /* code */
    }
    
    return 0;
}