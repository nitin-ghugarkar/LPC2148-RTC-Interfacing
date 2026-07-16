# LPC2148 RTC Interfacing

## Project Overview
This project demonstrates Real Time Clock (RTC) interfacing with the LPC2148 ARM7 microcontroller.

The internal RTC peripheral of LPC2148 is configured to display real-time clock information (Hours, Minutes, Seconds) through UART communication.

## Hardware Used
- LPC2148 ARM7 Development Board
- 12 MHz Crystal Oscillator
- UART to USB Converter
- PC (Serial Terminal)

## Software Used
- Keil uVision
- Flash Magic
- Embedded C

## Microcontroller
- LPC2148 (ARM7TDMI-S)

## Features
- RTC initialization and configuration
- Real-time clock generation
- Display time in HH:MM:SS format
- UART communication for monitoring time
- Register-level programming

## RTC Registers Used
- CCR  - Clock Control Register
- SEC  - Seconds Register
- MIN  - Minutes Register
- HOUR - Hours Register
- DOM  - Day of Month Register
- MONTH - Month Register
- YEAR - Year Register

## Working Principle
The LPC2148 internal RTC module keeps track of time using a clock source and updates the time registers continuously.

The microcontroller reads RTC values and sends formatted time data through UART to display on the serial terminal.

## Project Flow
1. Configure system clock
2. Initialize UART communication
3. Configure RTC registers
4. Start RTC clock
5. Read time values from RTC registers
6. Transmit time through UART

## Output
Example UART Output:
