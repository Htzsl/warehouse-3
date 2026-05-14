# Warehouse-3

This is a code repository containing learning projects for the 51 microcontroller (8051), featuring multiple basic peripheral drivers and applications.

## Project List

### 1. DS18B20 Temperature Sensor Project
Location: `2.DS18B20/`

Uses the DS18B20 digital temperature sensor for temperature measurement, including the following drivers:
- **onewire.c/h** - One-wire communication driver for DS18B20 communication
- **Key.c/h** - Button driver
- **Led.c/h** - LED display driver
- **Seg.c/h** - Seven-segment display driver
- **Init.c/h** - System initialization driver

Main features:
- Read data from the DS18B20 temperature sensor
- Display temperature value on seven-segment displays
- Button control and configuration

### 2. PCF8591 ADC/DAC Project
Location: `3.PCF8591/`

Uses the PCF8591 chip for analog-to-digital and digital-to-analog conversion, including the following drivers:
- **iic.c/h** - I2C communication driver
- **Key.c/h** - Button driver
- **Led.c/h** - LED, buzzer, and relay driver
- **Seg.c/h** - Seven-segment display driver
- **Init.c/h** - System initialization driver

Main features:
- Analog signal acquisition via ADC
- Analog signal output via DAC
- Voltage display and control

### 3. LED Control Project
Location: `LED/`

A simple LED control example for beginners.

## Hardware Environment

- **Crystal Frequency**: 12.000 MHz
- **Microcontroller**: 51 series (8051/52)
- **Development Environment**: Keil C51

## Driver Descriptions

### General Driver Interfaces

```c
// Button driver
unsigned char Key_Read();           // Read button value

// LED driver  
void Led_Disp(unsigned char addr, enable);  // LED display control

// Seven-segment display driver
void Seg_Disp(unsigned char wela, unsigned char dula, unsigned char point);  // Seven-segment display

// I2C driver
void I2CStart(void);               // I2C start signal
void I2CStop(void);                // I2C stop signal
void I2CSendByte(unsigned char byt);  // Send byte
unsigned char I2CReceiveByte(void);   // Receive byte
unsigned char Ad_Read(unsigned char addr);  // Read ADC
void Da_Write(unsigned char dat);     // Write DAC
```

### DS18B20 One-Wire Driver

```c
void Write_DS18B20(unsigned char dat);    // Write data
unsigned char Read_DS18B20(void);        // Read data
float Read_Temperature();                 // Read temperature
```

## Usage Instructions

1. Open the corresponding project file (.uvproj) using Keil C51.
2. Compile the project to generate the hex file.
3. Flash the hex file to the 51 microcontroller using a programmer.
4. Connect the corresponding peripheral hardware circuits.

## Directory Structure

```
warehouse-3/
├── 2.DS18B20/          # Temperature sensor project
│   ├── Driver/         # Driver code
│   └── User/           # User application
├── 3.PCF8591/          # ADC/DAC conversion project
│   ├── Driver/         # Driver code
│   └── User/           # User application
├── LED/                # LED control project
└── LICENSE             # License file
```

## Notes

- All projects use a clock frequency of 12 MHz.
- Buttons use software debouncing.
- Seven-segment displays use dynamic scanning.
- I2C communication is implemented via software simulation.

## License

This project is open-sourced under the MIT License.