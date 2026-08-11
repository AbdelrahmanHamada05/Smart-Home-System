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
#include <util\delay.h>

ADC_ConfigType config = {ADC_256_VREF, F_CPU_128};

int main(void)
{
	ADC_init(&config);
	LCD_init();
	LED_init();
	FlameSensor_init();
	DcMotor_Init();
	Buzzer_init();
	/* initialization for the lcd screen display
	 * */
	LCD_displayStringRowColumn(0, 0, "FAN IS OFF");
	LCD_displayStringRowColumn(1, 0, "Temp=20");
	LCD_displayStringRowColumn(1, 8, "LDR=100%");
    while(1)
    {

    	if(FlameSensor_getValue() == LOGIC_HIGH)
    	{
    		LCD_clearScreen();
    		LCD_displayStringRowColumn(0, 0, "CRITICAL ALERT!!");
    		Buzzer_on();
    		/* Looping until the flame sensor reads 0 again
    		 * */
    		while(FlameSensor_getValue() == LOGIC_HIGH);
    	}
    	else
    	{
			Buzzer_off();
    	}
    	/* Storing the temperature & light values
    	 * */
		uint8 temp = LM35_getTemperature();
		uint8 light = LDR_getLightIntensity();
		/* ---------------------------------------------------------------------------- */

		/* --------------------------- LCD Display Updates ---------------------------- */

		/* Overwriting unused characters after "FAN IS OFF"
		 * */
		LCD_displayStringRowColumn(0, 10, "      ");
		LCD_displayStringRowColumn(0, 0, "FAN IS ");
		LCD_displayStringRowColumn(1, 0, "Temp=");


		if(temp < 100)
		{
			LCD_moveCursor(1, 7);
			LCD_displayCharacter(' ');
		}
		else if(temp < 10)
		{
			LCD_moveCursor(1, 6);
			LCD_displayString("  ");
		}
		LCD_moveCursor(1, 5);
		LCD_intgerToString(LM35_getTemperature());

		LCD_displayStringRowColumn(1, 8, "LDR=");
		LCD_moveCursor(1, 12);
		LCD_intgerToString(LDR_getLightIntensity());
		/* overwrite old digits with spaces
		 */
		LCD_displayString("  ");
		LCD_displayStringRowColumn(1, 15, "%");

		/* ---------------------------------------------------------------------------- */

		/* --------------------- FAN Control Based on Temperature --------------------- */
		if(temp >= 40) {
			/*run fan at 100% speed*/
			DcMotor_Rotate(CW, 100);
			LCD_displayStringRowColumn(0, 7, "ON ");
		}
		else if(temp >= 35) {
			/*run fan at 75% speed*/
			DcMotor_Rotate(CW, 75);
			LCD_displayStringRowColumn(0, 7, "ON ");
		}
		else if(temp >= 30) {
			/*run fan at 50% speed*/
			DcMotor_Rotate(CW, 50);
			LCD_displayStringRowColumn(0, 7, "ON ");
		}
		else if(temp >= 25) {
			/*run fan at 25% speed*/
			DcMotor_Rotate(CW, 25);
			LCD_displayStringRowColumn(0, 7, "ON ");
		}
		else {
			/*stop fan*/
			DcMotor_Rotate(STOP, 0);
			LCD_displayStringRowColumn(0, 7, "OFF");
		}
		/* ---------------------------------------------------------------------------- */

		/* ---------------- LED Control Based on LDR (Light Intensity) ---------------- */
		if(light <= 15) {
			LED_on(LED_RED);
			LED_on(LED_GREEN);
			LED_on(LED_BLUE);
		}
		else if(light <= 50) {
			LED_on(LED_RED);
			LED_on(LED_GREEN);
			LED_off(LED_BLUE);
		}
		else if(light <= 70) {
			LED_on(LED_RED);
			LED_off(LED_GREEN);
			LED_off(LED_BLUE);
		}
		else {
			LED_off(LED_RED);
			LED_off(LED_GREEN);
			LED_off(LED_BLUE);
		}
		_delay_ms(100);
	}
    }



