# DC/AC Capacitance Meter

A simple microcontroller-based capacitance meter built using the **ATmega16A**.

## Overview
This project measures capacitance by monitoring the capacitor's voltage decay during discharge. The ATmega16A's internal ADC samples the voltage, while Timer1 handles the timing required for capacitance calculation.

## Features
- DC/AC capacitance measurement
- ADC-based voltage monitoring
- Timer1-based timing
- AVR C firmware
- Low-cost implementation

## Hardware
- ATmega16A microcontroller
- Capacitor measurement circuit
- Voltage sensing circuit
- Power supply

## Working Principle
1. The capacitor is charged.
2. The capacitor is discharged through a known resistance.
3. The ADC continuously monitors the voltage decay.
4. Timer1 measures the discharge time.
5. The capacitance is calculated using the discharge characteristics.

## Technologies
- Microcontroller: ATmega16A
- Programming: AVR C
- Peripheral: ADC
- Timer: Timer1

## Repository Structure
```text
├── src/
│   └── main.c
├── include/
│   └── headers.h
├── README.md
└── .gitignore
```

## Project Status
Developed as an embedded electronics project.

## Author
Madhavaraj
