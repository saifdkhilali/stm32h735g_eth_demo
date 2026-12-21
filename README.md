# STM32H735G-DK Ethernet Demo

The goal of this project is to control an LED on the STM32H735G-DK
board using a Python script running on a laptop over Ethernet.

## Hardware

- STM32H735G-DK
- Ethernet cable
- Laptop

## Software

- STM32CubeMX
- Keil MDK-ARM
- LwIP (bare-metal)
- Python 3

## Development Checklist

Done:
- Create and configure the STM32CubeMX project:
    + No RTOS for now
    + Plling mode 
- Configure Ethernet and LwIP
- Configure a static IP address
- Hardfault issue: Somewhere in LwIP stack a cache 
invalidation is called. Solution: bypass cache 
invalidation until we configure the MPU
(currently we are trying to keep it simple)
- Verify stable communication using ping

Ongoing:
- Implement a UDP server on the STM32

To be Done:
- Implement a UDP client in Python
- Define LED control commands (ON, OFF, TOGGLE)
- Control the LED from the Python script
- Test and document the communication