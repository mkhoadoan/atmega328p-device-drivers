#include "i2c.h"

void HAL_TWI_MASTER_INIT(uint32_t scl_frequency, uint8_t device_addr){

    TWSR = 0x00; // Set prescaler = 1
    TWBR = ( (_F_CPU_/scl_frequency) - 16 )/2; 

    /*
        If an MCU operates as an I2C slave, set its own address by shifting left device_addr
        IF an MCU operates as an I2C master, its address is assigned to be 0x00
    */
    TWAR = (device_addr << 1);

    // Enable TWI, ACK and Interrupt
    TWCR = (1 << TWINT) | (1 << TWSTA) | (1 << TWEN) | (1 << TWIE);

    // Set the SDA and SCL pins into input mode (pull up is optional)
    HAL_GPIO_INIT(&DDRC, &PORTC, PIN4, GPIO_INPUT);
    HAL_GPIO_INIT(&DDRC, &PORTC, PIN5, GPIO_INPUT);

    sei();

}
void HAL_TWI_SLAVE_INIT(uint32_t scl_frequency, uint8_t device_addr){

    TWSR = 0x00;  // Prescaler = 1
    TWBR = ( (_F_CPU_/scl_frequency) - 16 )/2; 

    TWAR = (device_addr << 1);  // Set own address
    TWCR = (1 << TWEA) | (1 << TWEN) | (1 << TWIE);  // Listen, ACK, interrupt

    HAL_GPIO_INIT(&DDRC, &PORTC, PIN4, GPIO_INPUT);
    HAL_GPIO_INIT(&DDRC, &PORTC, PIN5, GPIO_INPUT);

    sei();
}


/* 
    MASTER Tx

*/
void HAL_TWI_MASTER_Tx(uint8_t slave_addr, uint8_t data){

    TWI_MODE = I2C_MASTER_Tx; 
    TWI_SLAVE_ADDR = slave_addr << 1; 
    TWI_DATA = data;

    /*  
    Send START condition, if the START condition is sent successfully, 
    the TWI_STATUS will have the value of 0x08
    */
    TWCR = (1 << TWINT) | ( 1 << TWSTA) | ( 1 << TWEN) | (1 << TWIE);
}

/*
    Master Rx
*/
void HAL_TWI_MASTER_Rx(uint8_t slave_addr){

    TWI_MODE = I2C_MASTER_Rx;
    TWI_SLAVE_ADDR = (slave_addr << 1) | 1;

    TWCR = (1 << TWINT) | (1 << TWSTA) | (1 << TWEN) | (1 << TWIE);
}


/*
    Slave Tx
*/
void HAL_TWI_Slave_Tx(uint8_t data){

    TWI_MODE = I2C_Slave_Tx;
    TWI_DATA = data;

    TWCR = (1 << TWEN) | (1 << TWEA) | (1 << TWIE);

}

/*
    Slave Rx
*/
void HAL_TWI_Slave_Rx(void){

    TWI_MODE = I2C_Slave_Rx;

    TWCR = (1 << TWEN) | (1 << TWEA) | (1 << TWIE);

}

uint8_t HAL_TWI_GetRxData(void){
    
    return TWI_DATA; 
}
