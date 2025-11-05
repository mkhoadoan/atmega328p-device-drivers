#include "usart.h"
#include <util/delay.h>

void CheckTx_ISR(void){
    HAL_GPIO_TOGGLE(&PORTB, PIN1);
}

int main(void){
    
    HAL_GPIO_INIT(&DDRD, &PORTD, PIN1, GPIO_OUTPUT); // must be configured to be output when using as USART Tx
    HAL_UART_INIT(9600);

    HAL_GPIO_INIT(&DDRB, &PORTB, PIN1, GPIO_OUTPUT);
    HAL_GPIO_WRITE_TO_PIN(&PORTB, PIN1, GPIO_LOW);

    HAL_USART_Register_URDECplt_Callback(CheckTx_ISR);

    while (1)
    {
        /* code */
        HAL_USART_SendTxData(0xAF);
        _delay_ms(10);
    }

    return 0;
}