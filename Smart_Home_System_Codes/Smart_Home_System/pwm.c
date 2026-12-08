/******************************************************************************
 *
 * Module: Timer0 PWM Mode
 *
 * File Name: pwm.c
 *
 * Description: Fast PWM driver for the fan motor
 *
 * Author: Abdelrahman Hamada
 *
 ******************************************************************************/
#include "pwm.h"
#include <avr/io.h>

void PWM_Timer0_Start(uint8 duty_cycle)
{
    /* Configure OC0 (PB3 on ATmega32) as an output. */
    GPIO_setupPinDirection(OC0_PORT, OC0_PIN, PIN_OUTPUT);

    if (duty_cycle == 0)
    {
        /* Disconnect OC0 and hold the output low for a true stopped state. */
        TCCR0 = 0;
        OCR0 = 0;
        GPIO_writePin(OC0_PORT, OC0_PIN, LOGIC_LOW);
        return;
    }

    if (duty_cycle > 100)
    {
        duty_cycle = 100;
    }

    TCNT0 = 0;

    /*
     * Timer0 Fast PWM, non-inverting mode, clock = F_CPU / 8.
     * At the project's 16 MHz clock this gives about 7.8 kHz PWM.
     */
    TCCR0 = (1 << WGM00) | (1 << WGM01) |
            (1 << COM01) | (1 << CS01);

    if (duty_cycle >= 100)
    {
        OCR0 = 255;
    }
    else
    {
        OCR0 = (uint8)(((uint16)duty_cycle * 256U) / 100U);
    }
}
