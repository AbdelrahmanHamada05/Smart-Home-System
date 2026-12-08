/*
 ======================================================================================
 Name        : main.c
 Author      : Abdelrahman Hamada
 Description : Smart Home System
 Date        : 26/9/2025
 ======================================================================================
 */
#include "adc.h"
#include "hal.h"
#include <util/delay.h>

int main(void)
{
    ADC_ConfigType adcConfig = {ADC_256_VREF, F_CPU_128};
    uint8 temp;
    uint16 light;
    uint8 flameDetected = 0;
    uint8 previousFlameDetected = 0;

    ADC_init(&adcConfig);
    LCD_init();
    LED_init();
    FlameSensor_init();
    DcMotor_Init();
    Buzzer_init();

    LCD_clearScreen();

    while (1)
    {
        /*
         * Keep flame handling non-blocking: the buzzer remains active while
         * the input is asserted, but the application loop can continue to run.
         * The normal LCD and actuator updates are held during the alert,
         * matching the original behavior without a busy-wait lockup.
         */
        flameDetected = (FlameSensor_getValue() == LOGIC_HIGH);

        if (flameDetected)
        {
            if (!previousFlameDetected)
            {
                LCD_clearScreen();
                LCD_displayStringRowColumn(0, 0, "CRITICAL ALERT!!");
            }

            Buzzer_on();
        }
        else
        {
            Buzzer_off();

            if (previousFlameDetected)
            {
                LCD_clearScreen();
            }
        }

        /* Take one sample of each sensor and use it consistently this cycle. */
        temp = LM35_getTemperature();
        light = LDR_getLightIntensity();

        if (!flameDetected)
        {
            /* ----------------------- LCD Display Updates ----------------------- */
            LCD_displayStringRowColumn(0, 0, "FAN IS ");
            LCD_displayStringRowColumn(1, 0, "Temp=");
            LCD_displayStringRowColumn(1, 5, "   ");
            LCD_displayStringRowColumn(1, 8, "LDR=");
            LCD_displayStringRowColumn(1, 12, "   ");
            LCD_displayStringRowColumn(1, 15, "%");

            LCD_moveCursor(1, 5);
            LCD_intgerToString(temp);

            LCD_moveCursor(1, 12);
            LCD_intgerToString((int)light);

            /* ---------------- FAN Control Based on Temperature ---------------- */
            if (temp >= 40)
            {
                DcMotor_Rotate(CW, 100);
                LCD_displayStringRowColumn(0, 7, "ON ");
            }
            else if (temp >= 35)
            {
                DcMotor_Rotate(CW, 75);
                LCD_displayStringRowColumn(0, 7, "ON ");
            }
            else if (temp >= 30)
            {
                DcMotor_Rotate(CW, 50);
                LCD_displayStringRowColumn(0, 7, "ON ");
            }
            else if (temp >= 25)
            {
                DcMotor_Rotate(CW, 25);
                LCD_displayStringRowColumn(0, 7, "ON ");
            }
            else
            {
                DcMotor_Rotate(STOP, 0);
                LCD_displayStringRowColumn(0, 7, "OFF");
            }

            /* ---------------- LED Control Based on LDR ---------------- */
            if (light <= 15)
            {
                LED_on(LED_RED);
                LED_on(LED_GREEN);
                LED_on(LED_BLUE);
            }
            else if (light <= 50)
            {
                LED_on(LED_RED);
                LED_on(LED_GREEN);
                LED_off(LED_BLUE);
            }
            else if (light <= 70)
            {
                LED_on(LED_RED);
                LED_off(LED_GREEN);
                LED_off(LED_BLUE);
            }
            else
            {
                LED_off(LED_RED);
                LED_off(LED_GREEN);
                LED_off(LED_BLUE);
            }
        }

        previousFlameDetected = flameDetected;
        _delay_ms(100);
    }
}
