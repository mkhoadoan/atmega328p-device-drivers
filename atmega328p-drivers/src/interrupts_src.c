#include "interrupts.h"

#define _F_CPU_ 16000000UL

/*
    EXTERNAL INTERRUPT CONFIGURATIONS
    
*/
static void(*HAL_EXT_INT0_Callback)(void) = 0;
void HAL_EXT_INT0_Register_Callback(void (*Callback_Function_t)(void)){
    HAL_EXT_INT0_Callback = Callback_Function_t;
}

ISR(INT0_vect){
    if(HAL_EXT_INT0_Callback){
        HAL_EXT_INT0_Callback();
        EIFR |= (1 << INT0);
    }
}

static void (*HAL_EXT_INT1_Callback)(void) = 0;
void HAL_EXT_INT1_Register_Callback(void (*Callback_Function_t)(void)){
    HAL_EXT_INT1_Callback = Callback_Function_t;
}

ISR(INT1_vect){
    if(HAL_EXT_INT1_Callback){
        HAL_EXT_INT1_Callback();
        EIFR = (1 << INTF1);
    }
}

/*
    PIN CHANGE INTERRUPT CONFIGURATIONS
    @ PCINT0 
    @ PCINT1
    @ PCINT2
*/

static void (*HAL_PCINT0_Callback)(void) = 0;

void HAL_PCINT0_Register_Callback(void(*Callback_Fuction_t)(void)){
    HAL_PCINT0_Callback = Callback_Fuction_t;
}

ISR(PCINT0_vect){
    if(HAL_PCINT0_Callback){
        HAL_PCINT0_Callback();
        PCIFR |= (1 << PCIF0);
    }
}


static void (*HAL_PCINT1_Callback)(void) = 0;

void HAL_PCINT1_Register_Callback(void(*Callback_Fuction_t)(void)){
    HAL_PCINT1_Callback = Callback_Fuction_t;
}

ISR(PCINT1_vect){
    if(HAL_PCINT1_Callback){
        HAL_PCINT1_Callback();
        PCIFR |= (1 << PCIF1);
    }
}


static void (*HAL_PCINT2_Callback)(void) = 0;

void HAL_PCINT2_Register_Callback(void(*Callback_Fuction_t)(void)){
    HAL_PCINT2_Callback = Callback_Fuction_t;
}

ISR(PCINT2_vect){
    if(HAL_PCINT2_Callback){
        HAL_PCINT2_Callback();
        PCIFR |= (1 << PCIF2);
    }
}

/*
    TIMERS INTERRUPT HANDLERS
    @TIMNER0: OVERFLOW - COMPARE ISR
    @TIMNER1: OVERFLOW - COMPARE ISR
    @TIMNER2: OVERFLOW - COMPARE ISR  
*/

static void (*HAL_TIM0_Callback)(void) = 0; 

void HAL_TIM0_Register_Callback(void (*Callback_Function_t)(void)){
    HAL_TIM0_Callback = Callback_Function_t;
}

ISR(TIMER0_OVF_vect){

    if(HAL_TIM0_Callback){
        HAL_TIM0_Callback();
        TIFR0 |= (1 << TOV0);
    }
    
}

static void (*HAL_TIM1_Callback)(void) = 0;
void HAL_TIM1_Register_Callback(void (*Callback_Function_t)(void)){
    HAL_TIM1_Callback = Callback_Function_t;
}

ISR(TIMER1_OVF_vect){

    if(HAL_TIM1_Callback){
        HAL_TIM1_Callback();
        TIFR1 |= (1 << TOV1);
    }

}

static void (*HAL_TIM2_Callback)(void) = 0;
void HAL_TIM2_Register_Callback(void (*Callback_Function_t)(void)){
    HAL_TIM2_Callback = Callback_Function_t;
}

ISR(TIMER2_OVF_vect){

    if(HAL_TIM2_Callback){
        HAL_TIM2_Callback();
        TIFR2 |= (1 << TOV2);
    }

}

/*
    UART Interrupt Handlers
*/

volatile uint8_t USART_Rx_DATA = 0;
volatile uint8_t USART_Tx_DATA = 0;

static void (*HAL_USART_TxCplt_Callback)(void) = 0;
void HAL_USART_Register_TxCplt_Callback(USART_Callback_t Callback_Function_t){
    HAL_USART_TxCplt_Callback = Callback_Function_t;
}

static void (*HAL_USART_RxCplt_Callback)(void) = 0;
void HAL_USART_Register_RxCplt_Callback(USART_Callback_t Callback_Function_t){
    HAL_USART_RxCplt_Callback = Callback_Function_t;
}

static void (*HAL_USART_URDECplt_Callback)(void) = 0;
void HAL_USART_Register_URDECplt_Callback(USART_Callback_t Callback_Function_t){
    HAL_USART_URDECplt_Callback = Callback_Function_t;
}

ISR(USART_TX_vect){
    if(HAL_USART_TxCplt_Callback) HAL_USART_TxCplt_Callback();
}

ISR(USART_RX_vect){
    
    USART_Rx_DATA = UDR0;
    if(HAL_USART_RxCplt_Callback) HAL_USART_RxCplt_Callback();
    
}

ISR(USART_UDRE_vect){

    if(HAL_USART_URDECplt_Callback) HAL_USART_URDECplt_Callback();
    UCSR0B &= ~(1 << UDRIE0);
    UCSR0B |= (1 << TXCIE0);

}

/*
    I2C Interrupt Handlers:
    1. I2C Master Transmitt mode
    2. I2C Master Receive mode
    3. I2C Slave Transmitt mode
    4. I2C Slave Receive mode
*/

volatile TWI_Mode_t TWI_MODE    = I2C_IDLE;
volatile uint8_t TWI_DATA       = 0;
volatile uint8_t TWI_SLAVE_ADDR = 0x00;

static void(*HAL_TWI_TxCplt_Callback)(void) = 0;
void HAL_TWI_Register_TxCpltCallback(TWI_Callback_t Callback_Function_t){
    HAL_TWI_TxCplt_Callback = Callback_Function_t;
}

static void(*HAL_TWI_RxCplt_Callback)(void) = 0;
void HAL_TWI_Register_RxCpltCallback(TWI_Callback_t Callback_Function_t){
    HAL_TWI_RxCplt_Callback = Callback_Function_t;
}


ISR(TWI_vect){

    switch (TWI_STATUS)
    {
        /* MASTER TRANSMITTER*/

        case 0x08:
            TWDR = TWI_SLAVE_ADDR;  // Gửi SLA+W (đã shift và OR với 0 trong hàm Tx)
            TWCR = (1 << TWINT) | (1 << TWEN) | (1 << TWIE);
        break;

        case 0x18:
            TWDR = TWI_DATA;
            TWCR = (1 << TWINT) | (1 << TWEN) | (1 << TWIE);
        break;

        case 0x28:
            TWCR = (1 << TWINT) | (1 << TWSTO) | (1 << TWEN);
            TWI_MODE = I2C_IDLE;
            if(HAL_TWI_TxCplt_Callback) HAL_TWI_TxCplt_Callback();
        break;

        /*MASTER RECEIVE*/

        case 0x40: 
            TWCR = (1 << TWINT) | (1 << TWEN) | (1 << TWIE);
        break;
        
        case 0x50: //receive multiple bytes
            TWI_DATA = TWDR;
            TWCR = (1 << TWINT) | (1 << TWEA) | (1 << TWEN) | (1 << TWIE);
        break;

        case 0x58:
            TWI_DATA = TWDR;
            TWCR = (1 << TWINT) | (1 << TWSTO) | (1 << TWEN);
            TWI_MODE = I2C_IDLE;

            if(HAL_TWI_RxCplt_Callback) HAL_TWI_RxCplt_Callback();
        break;

        /*SLAVE RECEIVER*/
        case 0x60: 
        case 0x68: 
            TWCR = (1 << TWINT) | (1 << TWEA) | (1 << TWEN) | (1 << TWIE);
        break;

        case 0x80: 
        case 0x90:
            TWI_DATA = TWDR;
            if(HAL_TWI_RxCplt_Callback) HAL_TWI_RxCplt_Callback();
            TWCR = (1 << TWINT) | (1 << TWEA) | (1 << TWEN) | (1 << TWIE);
        break;    

        /*SLAVE TRANSMITTER*/
        case 0xA8:
        case 0xB0:
            TWDR = TWI_DATA;
            TWCR = (1 << TWINT) | (1 << TWEA) | (1 << TWEN) | (1 << TWIE);
        break;

        case 0xB8:
            if(HAL_TWI_TxCplt_Callback) HAL_TWI_TxCplt_Callback();
            TWCR = (1 << TWINT) | (1 << TWEA) | (1 << TWEN) | (1 << TWIE);
        break;

        case 0xC0:
        case 0xC8:
            TWI_MODE = I2C_IDLE;
            if(HAL_TWI_TxCplt_Callback) HAL_TWI_TxCplt_Callback();
            TWCR = (1 << TWINT) | (1 << TWEA) | (1 << TWEN) | (1 << TWIE);
        break;

    default:
        TWCR = (1 << TWINT) | (1 << TWEA) | (1 << TWEN) | (1 << TWIE);
        break;
    }
}
