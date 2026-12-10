# Priority-Based Load Shedding System

## Project Overview
The Priority-Based Load Shedding System is an Arduino-based prototype designed to manage electrical loads according to their priority during overload conditions.

## Problem Statement
When electrical demand exceeds the available capacity, unnecessary loads need to be disconnected to maintain the supply to essential loads.

## Objectives
- Monitor load current using an ACS712 current sensor.
- Divide electrical loads into different priority levels.
- Disconnect lower-priority loads during overload conditions.
- Provide system status through an LCD and buzzer.

## Hardware Components
- Arduino UNO
- ACS712 20A Current Sensor
- 4-Channel Relay Module
- 16×2 I2C LCD
- Buzzer
- BC547 Transistor
- Push Buttons
- Connecting Wires
- 12V DC Supply

## Working Principle
The Arduino reads current measurements from the ACS712 sensor and compares the measured current with a predefined threshold. When the threshold is exceeded, lower-priority loads are disconnected through relay control.

Priority levels:
- P1 – Essential Loads
- P2 – Important Loads
- P3 – Non-essential Loads

## Technologies Used
Arduino UNO | Embedded C/C++ | Current Sensing | Relay Control | Embedded Systems

## Project Status
Academic hardware prototype developed and tested.

## Future Scope
- Improve current measurement accuracy.
- Add IoT-based monitoring.
- Develop a more advanced load management mechanism.

## Note
This repository documents an academic prototype. Circuit diagrams, source code and additional project documentation will be added as they are organized.
