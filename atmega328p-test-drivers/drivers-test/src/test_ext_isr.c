#include "ext_isr.h"
#include "gpio.h"
#include <util/delay.h>

void EXT_INT0_Handler_t(){
    HAL_GPIO_TOGGLE(&PORTC, PIN0);
}

void EXT_INT1_Handler_t(){
    HAL_GPIO_TOGGLE(&PORTC, PIN1);
}

int main(void){

    HAL_GPIO_INIT(&DDRC, &PORTC, PIN0, GPIO_OUTPUT);
    HAL_GPIO_INIT(&DDRC, &PORTC, PIN1, GPIO_OUTPUT);
    HAL_GPIO_WRITE_TO_PIN(&PORTC, PIN0, GPIO_LOW);
    HAL_GPIO_WRITE_TO_PIN(&PORTC, PIN1, GPIO_HIGH);

    HAL_EXT_INT0_INIT(INT_LOGIC_CHANGE);
    HAL_EXT_INT1_INIT(INT_LOGIC_CHANGE);
    HAL_EXT_INT0_Register_Callback(EXT_INT0_Handler_t);
    HAL_EXT_INT1_Register_Callback(EXT_INT1_Handler_t);

    while (1)
    {
        /* code */
        _delay_us(10);
    }
    
    return 0;
}

