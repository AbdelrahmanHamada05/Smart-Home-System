# 🏠 Smart Home System — AVR Embedded C

A microcontroller-based **Smart Home System** implemented in **Embedded C for AVR**, integrating temperature, light-intensity, and flame detection sensors to automatically control a fan, RGB LEDs, and a buzzer.

The system continuously monitors the environment and displays the current conditions and actuator status on an LCD.

---

## 📌 Project Overview

The system provides three main automation functions:

1. 🌡️ **Temperature-based Fan Control**

   * Measures temperature using an LM35 sensor.
   * Automatically adjusts fan speed according to temperature.
   * Uses PWM to control the fan speed.

2. 💡 **Light-based RGB LED Control**

   * Measures ambient light using an LDR.
   * Controls RGB LEDs according to the measured light intensity.

3. 🔥 **Flame Detection & Critical Alert**

   * Monitors a flame sensor continuously.
   * Activates the buzzer immediately when a flame is detected.
   * Displays a critical alert on the LCD.

The LCD provides real-time feedback about the system's current state.

---

# 🧱 System Architecture

```text
                         ┌──────────────────┐
                         │   AVR MCU        │
                         │                  │
                         │  Control Logic   │
                         └────────┬─────────┘
                                  │
              ┌───────────────────┼───────────────────┐
              │                   │                   │
              ▼                   ▼                   ▼
        ┌──────────┐        ┌──────────┐       ┌──────────┐
        │   LM35   │        │   LDR    │       │  Flame   │
        │   Temp   │        │  Sensor  │       │  Sensor  │
        └────┬─────┘        └────┬─────┘       └────┬─────┘
             │                   │                  │
             ▼                   ▼                  ▼
        Fan / Motor          RGB LEDs            Buzzer
        PWM Control          Light Control       Alert
             │
             └──────────────────────────────────────┐
                                                    │
                                                    ▼
                                             ┌─────────────┐
                                             │     LCD     │
                                             │  Status &   │
                                             │ Sensor Data │
                                             └─────────────┘
```

---

# ✨ Features

* 🌡️ LM35 temperature monitoring
* 💡 LDR light-intensity measurement
* 🔥 Flame detection
* 🌀 Automatic DC fan control
* ⚡ PWM-based fan speed control
* 🔴🟢🔵 RGB LED control
* 🚨 Emergency buzzer alert
* 📟 Real-time LCD monitoring
* 🔄 Continuous environmental monitoring
* ⏱️ 100 ms control-loop interval

---

# 🔌 Hardware Components

| Component           | Function                   |
| ------------------- | -------------------------- |
| AVR Microcontroller | Main controller            |
| LM35                | Temperature measurement    |
| LDR                 | Ambient light measurement  |
| Flame Sensor        | Fire/flame detection       |
| DC Motor            | Fan                        |
| RGB LEDs            | Lighting indication        |
| Buzzer              | Emergency alarm            |
| LCD                 | System status display      |
| ADC                 | Analog sensor measurements |
| PWM                 | Fan speed control          |

---

# 🌡️ Temperature-Based Fan Control

The LM35 sensor is used to measure the ambient temperature.

The fan speed is automatically adjusted according to the measured temperature.

| Temperature | Fan Speed | Fan State |
| ----------: | --------: | --------- |
|    `< 25°C` |        0% | OFF       |
|   `25–29°C` |       25% | ON        |
|   `30–34°C` |       50% | ON        |
|   `35–39°C` |       75% | ON        |
|    `≥ 40°C` |      100% | ON        |

The control logic is implemented using the DC motor driver:

```c
if(temp >= 40) {
    DcMotor_Rotate(CW, 100);
}
else if(temp >= 35) {
    DcMotor_Rotate(CW, 75);
}
else if(temp >= 30) {
    DcMotor_Rotate(CW, 50);
}
else if(temp >= 25) {
    DcMotor_Rotate(CW, 25);
}
else {
    DcMotor_Rotate(STOP, 0);
}
```

This provides automatic thermal management while avoiding unnecessary fan operation at low temperatures.

---

# 💡 LDR-Based Lighting Control

The LDR measures ambient light intensity.

The RGB LEDs are controlled according to the measured percentage.

| LDR Reading | RGB LED State                |
| ----------: | ---------------------------- |
|     `≤ 15%` | 🔴🟢🔵 Red + Green + Blue ON |
|    `16–50%` | 🔴🟢 Red + Green ON          |
|    `51–70%` | 🔴 Red ON                    |
|     `> 70%` | All LEDs OFF                 |

The implementation progressively reduces the amount of artificial lighting as the environment becomes brighter.

```c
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
```

---

# 🔥 Flame Detection & Safety System

The flame sensor acts as the system's emergency input.

When a flame is detected:

```c
if(FlameSensor_getValue() == LOGIC_HIGH)
```

the system immediately:

1. Clears the LCD.
2. Displays a critical alert.
3. Activates the buzzer.
4. Waits until the flame is no longer detected.

```c
LCD_clearScreen();
LCD_displayStringRowColumn(0, 0, "CRITICAL ALERT!!");
Buzzer_on();
```

The buzzer remains active while the flame sensor continues to report a high signal.

Once the flame disappears, the buzzer is turned off.

---

# 📟 LCD Monitoring

The LCD provides real-time information about:

### Fan

```text
FAN IS ON
```

or:

```text
FAN IS OFF
```

### Temperature

```text
Temp=XX
```

### Light Intensity

```text
LDR=XX%
```

Under normal operation, the display continuously updates according to the latest sensor readings.

During a flame detection event, the LCD switches to:

```text
CRITICAL ALERT!!
```

---

# ⚙️ ADC Configuration

The ADC is initialized using:

```c
ADC_ConfigType config = {
    ADC_256_VREF,
    F_CPU_128
};
```

The configuration uses:

* ADC reference configuration: `ADC_256_VREF`
* ADC clock prescaler: `F_CPU_128`

The ADC is used to acquire analog values from sensors such as:

* LM35
* LDR

---

# 🌀 Fan PWM Control

The DC motor is controlled through:

```c
DcMotor_Rotate(direction, speed);
```

where the speed parameter represents the desired PWM duty cycle.

Example:

```c
DcMotor_Rotate(CW, 25);
```

corresponds to approximately:

```text
25% PWM duty cycle
```

while:

```c
DcMotor_Rotate(CW, 100);
```

corresponds to:

```text
100% PWM duty cycle
```

This enables smooth fan-speed control rather than simple ON/OFF operation.

---

# 🔄 Main Control Loop

The system continuously executes the following sequence:

```text
┌───────────────────────────┐
│       Start System        │
└─────────────┬─────────────┘
              ▼
       Initialize Drivers
              │
              ▼
       Check Flame Sensor
              │
       ┌──────┴──────┐
       │             │
    Flame?          No
       │             │
       ▼             ▼
 Critical Alert   Read Sensors
 Buzzer ON            │
       │              ├──────────────┐
       │              ▼              ▼
       │        Read Temperature   Read LDR
       │              │              │
       │              ▼              ▼
       │         Control Fan     Control LEDs
       │              │              │
       │              └──────┬───────┘
       │                     ▼
       │                Update LCD
       │                     │
       └─────────────────────┘
                             │
                             ▼
                         100 ms Delay
                             │
                             ▼
                        Repeat Loop
```

---

# 🧩 Software Modules

The project is structured around hardware abstraction modules.

| Module        | Responsibility               |
| ------------- | ---------------------------- |
| `ADC`         | Analog-to-digital conversion |
| `LM35`        | Temperature measurement      |
| `LDR`         | Light-intensity measurement  |
| `FlameSensor` | Flame detection              |
| `DcMotor`     | Fan/motor control            |
| `LED`         | RGB LED control              |
| `Buzzer`      | Emergency alarm              |
| `LCD`         | User interface/display       |
| `HAL`         | Hardware abstraction layer   |

The main application coordinates these modules rather than directly manipulating hardware registers.

---

# 🛠️ Technologies

* **Embedded C**
* **AVR Microcontroller**
* **ADC**
* **PWM**
* **GPIO**
* **LCD Interface**
* **DC Motor Control**
* **Sensor Interfacing**
* **Hardware Abstraction Layer (HAL)**

---

# 📁 Suggested Project Structure

```text
Smart-Home/
│
├── APP/
│   └── main.c
│
├── HAL/
│   ├── LCD/
│   ├── LED/
│   ├── FlameSensor/
│   ├── DcMotor/
│   ├── Buzzer/
│   ├── LM35/
│   └── LDR/
│
├── MCAL/
│   └── ADC/
│
├── LIB/
│   └── common_macros.h
│
└── README.md
```

---

# 🚀 How the System Behaves

### Normal Conditions

The system continuously monitors:

```text
Temperature
     │
     ▼
Fan Speed
```

and:

```text
Light Intensity
     │
     ▼
RGB Lighting
```

while displaying the current values on the LCD.

### Fire Detection

When the flame sensor becomes active:

```text
Flame Detected
      │
      ├──► Buzzer ON
      │
      └──► LCD: CRITICAL ALERT!!
```

The system remains in the alert condition until the flame sensor returns to its inactive state.

---

# 🎯 Learning Objectives

This project demonstrates practical experience with:

* Embedded C programming
* AVR microcontroller development
* Hardware abstraction layers
* ADC-based sensor acquisition
* PWM generation
* DC motor control
* LCD interfacing
* Digital GPIO control
* Environmental sensing
* Embedded control logic
* Safety-critical event handling
* Modular driver architecture

---

## 👨‍💻 Authors

**Basel Sherif**
**Abdelrahman Hamada**

Electronics & Communication Engineering
Cairo University

---

## ⭐ Summary

The **Smart Home System** is an AVR-based embedded application that combines multiple sensors and actuators into an automated home-control system.

It demonstrates how an embedded controller can continuously sense environmental conditions and respond automatically by controlling a **PWM-driven fan, RGB lighting, and emergency buzzer**, while providing real-time information through an LCD interface.

The project combines **ADC, PWM, GPIO, LCD communication, sensor interfacing, and modular HAL/MCAL driver design** into a complete embedded system.
