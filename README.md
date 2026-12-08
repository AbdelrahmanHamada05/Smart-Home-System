# Smart Home System — AVR Embedded C

An AVR-based smart-home automation prototype using an **ATmega32** to monitor temperature, ambient light, and a digital flame-sensor signal. The firmware controls a PWM-driven DC fan, RGB indicator LEDs, and a buzzer, while displaying sensor readings and the alarm state on an LCD.

The Eclipse AVR project preferences in this repository specify an **ATmega32 clock of 16 MHz**.

---

## Features

### Temperature-based fan control

The LM35 is read through ADC channel 1. The fan speed is selected according to the measured temperature:

| Temperature | Fan PWM duty | Fan state |
|---|---:|---|
| Below 25°C | 0% | OFF |
| 25–29°C | 25% | ON |
| 30–34°C | 50% | ON |
| 35–39°C | 75% | ON |
| 40°C and above | 100% | ON |

Timer0 is configured for Fast PWM, non-inverting output on OC0, using a clock divider of 8. At 16 MHz, the PWM frequency is approximately **7.8 kHz**.

### LDR-based lighting control

The LDR analog output is read through ADC channel 0 and mapped linearly to a percentage from 0 to 100 by the LDR driver. The application selects the RGB LED state:

| LDR percentage | Red | Green | Blue |
|---:|:---:|:---:|:---:|
| 0–15% | ON | ON | ON |
| 16–50% | ON | ON | OFF |
| 51–70% | ON | OFF | OFF |
| Above 70% | OFF | OFF | OFF |

The percentage mapping assumes the sensor-divider polarity used by the current Proteus circuit. A different LDR divider arrangement may require reversing or recalibrating the mapping.

### Flame detection and alert

The application reads the digital flame-sensor output on PD2. A HIGH input activates the buzzer and displays \`CRITICAL ALERT!!\` on the LCD. The alert remains active while the input remains HIGH.

Flame handling is non-blocking: the main loop continues polling instead of waiting inside a tight loop for the signal to clear. During the alert, the normal LCD and fan/lighting updates are held; the buzzer remains active.

> This is an educational prototype, not a certified fire-detection or life-safety system. Do not rely on it for real fire protection.

---

## Hardware and pin map

The following assignments come from the current driver headers:

| Function | ATmega32 pin / channel |
|---|---|
| LDR analog input | PA0 / ADC0 |
| LM35 analog input | PA1 / ADC1 |
| DC motor driver input 1 | PB0 |
| DC motor driver input 2 | PB1 |
| Fan PWM output | PB3 / OC0 |
| RGB red LED | PB5 |
| RGB green LED | PB6 |
| RGB blue LED | PB7 |
| LCD RS | PD0 |
| LCD Enable | PD1 |
| Flame sensor digital output | PD2 |
| Buzzer | PD3 |
| LCD data bus | PORTC (8-bit mode) |

Check the Proteus schematic and the connected modules against this table before applying power. Motor loads must be driven through an appropriate motor driver, not directly from MCU pins.

---

## Firmware architecture

The firmware is divided into the following source modules in the AVR project:

| Module | Responsibility |
|---|---|
| \`main.c\` | Initializes modules and runs the periodic monitoring/control loop |
| \`adc.c/.h\` | ADC configuration and channel conversion |
| \`lm35_sensor.c/.h\` | Temperature conversion |
| \`ldr.c/.h\` | Light-intensity percentage conversion |
| \`flame_sensor.c/.h\` | Digital flame input |
| \`pwm.c/.h\` | Timer0 Fast PWM output |
| \`dcmotor.c/.h\` | Fan motor direction and speed control |
| \`led.c/.h\` | RGB LED control |
| \`buzzer.c/.h\` | Buzzer control |
| \`lcd.c/.h\` | LCD initialization and display functions |
| \`gpio.c/.h\` | GPIO abstraction |
| \`hal.h\` | Includes the application-facing peripheral drivers |

The main loop samples the flame input, temperature, and light level. During normal operation it updates the LCD, fan duty, and RGB LEDs, then delays for 100 ms. On a flame alert, the buzzer and alert display take priority.

---

## ADC configuration

The application initializes the ADC using:

\`\`\`c
ADC_ConfigType adcConfig = {ADC_256_VREF, F_CPU_128};
ADC_init(&adcConfig);
\`\`\`

This selects the internal 2.56 V reference setting and an ADC prescaler of 128. With the documented 16 MHz CPU clock, the ADC clock is 125 kHz.

The project type header provides \`F_CPU=16000000UL\` as a fallback if the build environment has not already defined it. The project preference file also records the ATmega32 and 16 MHz target.

---

## Repository layout

\`\`\`text
Smart-Home-System/
├── README.md
├── Simulation/
│   └── Mini_Project_3.pdsprj
└── Smart_Home_System_Codes/
    └── Smart_Home_System/
        ├── main.c
        ├── adc.c / adc.h
        ├── buzzer.c / buzzer.h
        ├── dcmotor.c / dcmotor.h
        ├── flame_sensor.c / flame_sensor.h
        ├── gpio.c / gpio.h
        ├── lcd.c / lcd.h
        ├── ldr.c / ldr.h
        ├── led.c / led.h
        ├── lm35_sensor.c / lm35_sensor.h
        └── pwm.c / pwm.h
\`\`\`

---

## Build and simulation

1. Import \`Smart_Home_System_Codes/Smart_Home_System\` as an AVR Eclipse / Microchip Studio project.
2. Confirm the target device is **ATmega32** and the clock is **16 MHz**.
3. Build the firmware in the IDE and load the generated HEX file into the ATmega32 in the Proteus project under \`Simulation\`.
4. Check that the sensor output levels and LDR divider polarity match the assumptions above.

The project metadata was aligned with the \`Smart_Home_System\` folder name. The source changes in this update have **not** been compiled or run in Proteus; these steps still need to be completed.

---

## Authors

**Basel Sherif** and **Abdelrahman Hamada**  
Electronics & Communication Engineering — Cairo University
