#include "i2c.h"
#include <util/delay.h>

#define SCL_FREQ    100000UL
#define MASTER_ADDR 0x00

#define SLAVE_ADDR 0x50


/*  I2C interrupt will call this function in order to blink led on pin PB0 
    to indicate the transmission is in action.
*/

void onReceive(){
   HAL_GPIO_TOGGLE(&PORTD, PIN0);
}

int main(void){

    HAL_GPIO_INIT(&DDRD, &PORTD, PIN0, GPIO_OUTPUT);
    HAL_GPIO_WRITE_TO_PIN(&PORTD, PIN0, GPIO_LOW);

    HAL_GPIO_INIT(&DDRC, &PORTC,  PIN0, GPIO_OUTPUT);
    HAL_GPIO_WRITE_TO_PIN(&PORTC, PIN0, GPIO_LOW);
    
    HAL_TWI_SLAVE_INIT(SCL_FREQ, SLAVE_ADDR);
    HAL_TWI_Register_RxCpltCallback(onReceive);


    while (1){
    
        if(HAL_TWI_GetRxData() == 0xFF){
            HAL_GPIO_TOGGLE(&PORTC, PIN0);
        }

    }
    
    return 0;
}