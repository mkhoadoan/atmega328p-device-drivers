#include "i2c.h"
#include <util/delay.h>

#define SCL_FREQ    100000UL
#define MASTER_ADDR 0x00

#define SLAVE_ADDR 0x50


/*  I2C interrupt will call this function in order to blink led on pin PB0 
    to indicate the transmission is in action.
*/

void onTransmitt(){
   HAL_GPIO_TOGGLE(&PORTB, PIN0);
}

int main(void){

    HAL_GPIO_INIT(&DDRB, &PORTB, PIN0, GPIO_OUTPUT);
    HAL_GPIO_WRITE_TO_PIN(&PORTB, PIN0, GPIO_LOW);

    HAL_GPIO_INIT(&DDRD, &PORTD, PIN0, GPIO_OUTPUT);
    HAL_GPIO_WRITE_TO_PIN(&PORTD, PIN0, GPIO_LOW);
    
    HAL_TWI_MASTER_INIT(SCL_FREQ, MASTER_ADDR);
    HAL_TWI_Register_TxCpltCallback(onTransmitt);


    while (1){

        HAL_TWI_MASTER_Tx(SLAVE_ADDR, 0xFF); //check the eeprom address byte
        _delay_ms(10);
        if(TWI_STATUS == 0x28){
            HAL_GPIO_TOGGLE(&PORTD, PIN0);
        }
    }
    
    return 0;
}