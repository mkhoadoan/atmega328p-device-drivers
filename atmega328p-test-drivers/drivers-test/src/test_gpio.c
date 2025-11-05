#include "gpio.h"
#include <util/delay.h>

int main(void){

    HAL_GPIO_INIT(&DDRB, &PORTB, PIN0, GPIO_OUTPUT);
    // HAL_GPIO_INIT(&DDRC, &PORTC, PIN0, GPIO_INPUT_PULLUP);
    // HAL_GPIO_WRITE_TO_PIN(&PORTB, PIN0, GPIO_LOW);
    
    while(1)
    {
       if(HAL_GPIO_READ_FROM_PIN(&PINC, PIN0) == GPIO_LOW){
        HAL_GPIO_WRITE_TO_PIN(&PORTB, PIN0, GPIO_HIGH);
        _delay_ms(100);
       }
       else{
        HAL_GPIO_WRITE_TO_PIN(&PORTB, PIN0, GPIO_LOW);
        _delay_ms(1);
       }
        
    }
   
    return 0;
}

