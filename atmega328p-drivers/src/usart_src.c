#include <avr/io.h>
#include "usart.h"

static void USART_ConfigCommon(uint16_t ubrr){

    /*Set Baudrate*/

    UBRR0H = (uint8_t)(ubrr >> 8);
    UBRR0L = (uint8_t)(ubrr & 0xFF);

    /* Default frame: 8N1 */
    UCSR0C |= USART_CHAR_8BIT | USART_STOP_1BIT | USART_PARITY_NONE;

    /* Enable TX and RX */
    UCSR0B = (1 << RXEN0) | (1 << TXEN0);

    /* Enable RX interrupt by default */
    UCSR0B |= (1 << RXCIE0);

    UCSR0B = (1 << TXEN0) | (1 << RXEN0) | (1 << RXCIE0) | (1 << TXCIE0);


    sei();
}

void HAL_UART_INIT(uint32_t baudrate){

    uint16_t ubrr = (F_CPU / (16UL * baudrate)) - 1;
    UCSR0C = (0 << UMSEL01) | (0 << UMSEL00); 
    USART_ConfigCommon(ubrr);
}

void HAL_USART_INIT(uint32_t baudrate){

    uint16_t ubrr = (F_CPU / (2UL * baudrate)) - 1;
    UCSR0C = (0 << UMSEL01) | (1 << UMSEL00); 
    DDRB |= (1 << PB0); 
    USART_ConfigCommon(ubrr);
}

void HAL_USART_SendTxData(uint8_t data){
    
    USART_Tx_DATA = data;

    if(UCSR0A & ( 1 << UDRE0)){
        UDR0 = USART_Tx_DATA;
    }

    UCSR0B |= (1 << UDRIE0);
}

uint8_t HAL_USART_GetRxData(void){

    return USART_Rx_DATA;
}