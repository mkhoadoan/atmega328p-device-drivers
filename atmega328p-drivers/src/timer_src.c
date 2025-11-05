#include "timer.h"
/* ================================================================
   TIMER0 - 8-bit
   ================================================================ */
void HAL_TIMER0_INIT(TMR0_Mode_t mode, TMR0_Prescaler_t prescaler)
{
    TCCR0A = 0;
    TCCR0B = 0;
    TCNT0 = 0;
    TIFR0 = 0xFF;

    switch (mode) {
        case TMR0_MODE_NORMAL:
            // default = 0
            TIMSK0 |= (1 << TOIE0);
            break;

        case TMR0_MODE_CTC:
            TCCR0A |= (1 << WGM01);
            TIMSK0 |= (1 << OCIE0A);
            break;

        case TMR0_MODE_FAST_PWM:
            TCCR0A |= (1 << WGM00) | (1 << WGM01);
            break;

        case TMR0_MODE_PHASE_CORRECT_PWM:
            TCCR0A |= (1 << WGM00);
            break;
    }

    TCCR0B |= prescaler;
    sei();
}

void HAL_TIMER0_SET_COMPARE_A(uint8_t value){
    OCR0A = value;
}

void HAL_TIMER0_SET_COMPARE_B(uint8_t value){
    OCR0B = value;
}

/* ================================================================
   TIMER1 - 16-bit
   ================================================================ */
void HAL_TIMER1_INIT(TMR1_Mode_t mode, TMR1_Prescaler_t prescaler)
{
    TCCR1A = 0;
    TCCR1B = 0;
    TCNT1 = 0;
    TIFR1 = 0xFF;

    switch (mode)
    {
        case TMR1_MODE_NORMAL:
            // WGM13:0 = 0000
            TIMSK1 |= (1 << TOIE1);
            break;

        case TMR1_MODE_CTC_OCR1A:
            // WGM13:0 = 0100
            TCCR1B |= (1 << WGM12);
            TIMSK1 |= (1 << OCIE1A);
            break;

        case TMR1_MODE_FAST_PWM_8BIT:
            // WGM13:0 = 0101
            TCCR1A |= (1 << WGM10);
            TCCR1B |= (1 << WGM12);
            break;

        case TMR1_MODE_FAST_PWM_9BIT:
            // WGM13:0 = 0110
            TCCR1A |= (1 << WGM11);
            TCCR1B |= (1 << WGM12);
            break;

        case TMR1_MODE_FAST_PWM_10BIT:
            // WGM13:0 = 0111
            TCCR1A |= (1 << WGM10) | (1 << WGM11);
            TCCR1B |= (1 << WGM12);
            break;

        case TMR1_MODE_FAST_PWM_ICR1:
            // WGM13:0 = 1110
            TCCR1A |= (1 << WGM11);
            TCCR1B |= (1 << WGM12) | (1 << WGM13);
            break;

        case TMR1_MODE_FAST_PWM_OCR1A:
            // WGM13:0 = 1111
            TCCR1A |= (1 << WGM10) | (1 << WGM11);
            TCCR1B |= (1 << WGM12) | (1 << WGM13);
            break;

        case TMR1_MODE_PHASE_CORRECT_PWM_8BIT:
            // WGM13:0 = 0001
            TCCR1A |= (1 << WGM10);
            break;

        case TMR1_MODE_PHASE_CORRECT_PWM_9BIT:
            // WGM13:0 = 0010
            TCCR1A |= (1 << WGM11);
            break;

        case TMR1_MODE_PHASE_CORRECT_PWM_10BIT:
            // WGM13:0 = 0011
            TCCR1A |= (1 << WGM10) | (1 << WGM11);
            break;
    }

    // Start timer
    TCCR1B |= prescaler;
    
    sei();
       
}

void HAL_TIMER1_SET_COMPARE_A(uint16_t value) {
    OCR1A = value;
}

void HAL_TIMER1_SET_COMPARE_B(uint16_t value) {
    OCR1B = value;
}


/* ================================================================
   TIMER2 - 8-bit
   ================================================================ */
void HAL_TIMER2_INIT(TMR2_Mode_t mode, TMR2_Prescaler_t prescaler)
{
    TCCR2A = 0;
    TCCR2B = 0;
    TCNT2 = 0;
    TIFR2 = 0xFF;
    
    switch (mode)
    {
        case TMR2_MODE_NORMAL:
            TIMSK2 |= (1 << TOIE2);
            break;

        case TMR2_MODE_CTC:
            TCCR2A |= (1 << WGM21);
            TIMSK2 |= (1 << OCIE2A);
            break;

        case TMR2_MODE_FAST_PWM:
            TCCR2A |= (1 << WGM20) | (1 << WGM21);
            break;

        case TMR2_MODE_PHASE_CORRECT_PWM:
            TCCR2A |= (1 << WGM20);
            break;
    }

    TCCR2B |= prescaler;
    sei();
}

void HAL_TIMER2_SET_COMPARE_A(uint8_t value) {
    OCR2A = value;
}

void HAL_TIMER2_SET_COMPARE_B(uint8_t value) {
    OCR2B = value;
}

