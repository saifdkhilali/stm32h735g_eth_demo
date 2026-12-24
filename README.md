# STM32H735G-DK Ethernet Demo

The goal of this project is to develop a modular Ethernet communication
framework using the STM32H735G-DK and lwIP, supporting UDP and TCP
through a common communication interface, with advanced features such
as MQTT and TLS encryption.

## Hardware

- STM32H735G-DK
- Ethernet cable
- Laptop

## Development Tools

- STM32CubeMX V6.19.0
- Keil MDK-ARM V5.37
- ARM Compiler V6.18 (ARMCLANG)
- Windows PowerShell

## Libraries and Middleware

| Component | Version |
|---|---|
| STM32CubeH7 Firmware Package | V1.13.1 |
| STM32H7 HAL | V1.11.7 |
| lwIP | V2.2.1 |
| FreeRTOS Kernel | V10.6.2 |
| CMSIS-RTOS2 API header | V2.1.3 |

## Development Checklist

### Bare-metal Ethernet

- [x] Configure Ethernet and lwIP using STM32CubeMX.
- [x] Configure polling-based Ethernet reception.
- [x] Configure static IP addressing.
- [x] Resolve a HardFault by avoiding cache invalidation when D-Cache is disabled.
- [x] Validate Ethernet communication using ping.

### UDP Communication

- [x] Implement a UDP echo server using the lwIP Raw API.
- [x] Implement callback-based reception.
- [x] Develop a PowerShell UDP client.
- [x] Validate bidirectional UDP communication.

### FreeRTOS Integration

- [x] Integrate FreeRTOS using CMSIS-RTOS2.
- [x] Configure TIM6 as the HAL time base.
- [x] Configure interrupt-driven Ethernet reception.
- [x] Verify semaphore-based synchronization.
- [x] Resolve ARM Compiler 6 compatibility issues.
- [x] Validate Ethernet communication using ping.

## ARM Compiler 6 Compatibility

STM32CubeMX generates the FreeRTOS RVDS portability layer, which is
incompatible with ARM Compiler 6 in this configuration.

To resolve this issue, the GCC folder was copied from the original
STM32CubeH7 firmware package into the project.

The Keil include path and port.c source file were updated to use:

    FreeRTOS/Source/portable/GCC/ARM_CM4F

Instead of:

    FreeRTOS/Source/portable/RVDS/ARM_CM4F

This modification must be preserved when regenerating the project
with STM32CubeMX.