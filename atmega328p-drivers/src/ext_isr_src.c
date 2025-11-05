#include "ext_isr.h"
/*
    EXTERNAL INTERRUPT CONFIGURATIONS
    
*/

void HAL_EXT_INT0_INIT(ext_int_mode_t ext_int_mode_x){

    EIFR = (1 << INTF0); // Clear the interrupt flag

    switch (ext_int_mode_x)
    {
        case INT_LOW_LEVEL: // 00
            EICRA &= ~( (1 << ISC01) | (1 << ISC00) );  // clear the reg to ensure everything is OK!
            EICRA &= ~( (1 << ISC01) | (1 << ISC00) ); 
        break;
        
        case INT_LOGIC_CHANGE: // 01
            EICRA &= ~( (1 << ISC01) | (1 << ISC00) ); 
            EICRA |= (1 << ISC00);
        break;
        
        case INT_FALLING_EDGE: // 10
            EICRA &= ~( (1 << ISC01) | (1 << ISC00) ); 
            EICRA = (EICRA | (1 << ISC01)) & ~(1 << ISC00);
        break;
        
        case INT_RISING_EDGE: // 11
            EICRA &= ~( (1 << ISC01) | (1 << ISC00) ); 
            EICRA |=  ( (1 << ISC01) | (1 << ISC00) ); 
        break;
        
        default: //DEFAULT MODE: FALLING EDGE
            EICRA &= ~( (1 << ISC01) | (1 << ISC00) ); 
            EICRA |=  ( (1 << ISC01) | (1 << ISC00) ); 
        break;
    }

    DDRD &= ~ (1 << PD2); // enable pin as input
    PORTD |=  (1 << PD2); // enable pull up resistor (opt.)

    EIMSK |= (1 << INT0); // Enable bit mask interrupt 

    sei(); // Enable the global interrupt
}

void HAL_EXT_INT1_INIT(ext_int_mode_t ext_int_mode_x){

    EIFR = (1 << INTF1);

    switch (ext_int_mode_x)
    {
        case INT_LOW_LEVEL: // 00
            EICRA &= ~( (1 << ISC11) | (1 << ISC10) );  // clear the reg to ensure everything is OK!
            EICRA &= ~( (1 << ISC11) | (1 << ISC10) ); 
        break;
        
        case INT_LOGIC_CHANGE: // 01
            EICRA &= ~( (1 << ISC11) | (1 << ISC10) ); 
            EICRA |= (1 << ISC10);
        break;
        
        case INT_FALLING_EDGE: // 10
            EICRA &= ~( (1 << ISC11) | (1 << ISC10) ); 
            EICRA = (EICRA | (1 << ISC11)) & ~(1 << ISC10);
        break;
        
        case INT_RISING_EDGE: // 11
            EICRA &= ~( (1 << ISC11) | (1 << ISC10) ); 
            EICRA |=  ( (1 << ISC11) | (1 << ISC10) ); 
        break;
        
        default: //DEFAULT MODE: FALLING EDGE
            EICRA &= ~( (1 << ISC11) | (1 << ISC10) ); 
            EICRA |=  ( (1 << ISC11) | (1 << ISC10) ); 
        break;
    }

    DDRD &= ~ (1 << PD3); // configure pin as input
    PORTD |=  (1 << PD3); // enable pull-up resistor

    EIMSK |= (1 << INT1); // Enable bit mask interrupt 

    sei(); // Enable the global interrupt
}

void HAL_PCINT0_INIT(uint8_t pin_mask){
    PCIFR |= (1 << PCIF0);
    PCICR |= (1 << PCIE0);
    PCMSK0 = pin_mask;
    sei();
}

void HAL_PCINT1_INIT(uint8_t pin_mask){
    PCIFR |= (1 << PCIF1);
    PCICR |= (1 << PCIE1);
    PCMSK1 = pin_mask;
    sei();
}


void HAL_PCINT2_INIT(uint8_t pin_mask){
    PCIFR |= (1 << PCIF2);
    PCICR |= (1 << PCIE2);
    PCMSK2 = pin_mask;
    sei();
}

