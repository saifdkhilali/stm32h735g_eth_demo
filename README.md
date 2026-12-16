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

- [x] Create and configure the STM32CubeMX project
- [x] Configure Ethernet and LwIP
- [x] Configure a static IP address
- [ ] Resolve the Ethernet HardFault
- [ ] Verify stable communication using ping
- [ ] Implement a UDP server on the STM32
- [ ] Implement a UDP client in Python
- [ ] Define LED control commands (ON, OFF, TOGGLE)
- [ ] Control the LED from the Python script
- [ ] Test and document the communication