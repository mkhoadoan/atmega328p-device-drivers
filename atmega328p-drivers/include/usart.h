#ifndef _USART_H_
#define _USART_H_

#include <avr/io.h>
#include <stdint.h>
#include <stdbool.h>
#include "interrupts.h"
#include "gpio.h"

/* Parity options */
#define USART_PARITY_NONE   0
#define USART_PARITY_EVEN   (1<<UPM01)
#define USART_PARITY_ODD    ((1<<UPM01)|(1<<UPM00))

/* Stop bit options */
#define USART_STOP_1BIT     0
#define USART_STOP_2BIT     (1<<USBS0)

/* Character size options */
#define USART_CHAR_8BIT     ((1<<UCSZ01)|(1<<UCSZ00))

void HAL_UART_INIT(uint32_t baudrate);
void HAL_USART_INIT(uint32_t baudrate);

void HAL_USART_SendTxData(uint8_t data);
uint8_t HAL_USART_GetRxData(void);

void HAL_TWI_Register_TxCpltCallback(TWI_Callback_t Callback_Function_t);
void HAL_TWI_Register_RxCpltCallback(TWI_Callback_t Callback_Function_t);

#endif