/******************************************************************************
 *
 * Module: Flame Sensor
 *
 * File Name: flame_sensor.c
 *
 * Description: Source file for the Flame Sensor driver
 *
 * Author: Abdelrahman Hamada
 *
 ******************************************************************************/
#include "flame_sensor.h"

/*
 * The sensor's digital output is read by the MCU, so the pin must be an input.
 */
void FlameSensor_init(void)
{
    GPIO_setupPinDirection(FLAME_SENSOR_PORT, FLAME_SENSOR_PIN, PIN_INPUT);
}

uint8 FlameSensor_getValue(void)
{
    return GPIO_readPin(FLAME_SENSOR_PORT, FLAME_SENSOR_PIN);
}
