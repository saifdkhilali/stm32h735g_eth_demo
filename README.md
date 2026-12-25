# STM32H735G-DK Ethernet Demo

The goal of this project is to develop a modular Ethernet communication
framework using the STM32H735G-DK and lwIP, supporting UDP and TCP
through a common communication interface, with advanced features such
as MQTT and TLS encryption.

## Hardware

- STM32H735G-DK
- Ethernet cable
- USB cable (ST-LINK and Virtual COM Port)
- Laptop

## Development Tools

- STM32CubeMX V6.19.0
- Keil MDK-ARM V5.37
- ARM Compiler V6.18 (ARMCLANG)
- SEGGER SystemView V4.12a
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
- [x] Automate FreeRTOS port restoration using a PowerShell pre-build script.
- [x] Implement a green LED heartbeat.
- [x] Resolve standalone execution failure caused by ARM semihosting.
- [x] Validate Ethernet communication without the debugger.

### SEGGER SystemView Integration

- [x] Integrate SEGGER SystemView with FreeRTOS.
- [x] Configure the DWT cycle counter.
- [x] Implement interrupt-based UART trace transport.
- [x] Use the onboard ST-LINK Virtual COM Port.
- [x] Verify FreeRTOS event reception without the debugger.
- [x] Verify Ethernet communication while recording events.

## Network Configuration

| Parameter | Value |
|---|---|
| IP Address | 169.254.217.100 |
| Subnet Mask | 255.255.0.0 |
| Gateway | 0.0.0.0 |
| DHCP | Disabled |
| PHY | LAN8742 |

## ARM Compiler 6 Compatibility

STM32CubeMX generates the FreeRTOS RVDS portability layer, which is
incompatible with ARM Compiler 6 in this configuration.

The GCC portability layer was copied from the original STM32CubeH7
firmware package.

The Keil include path and port.c source file were updated to use:

    FreeRTOS/Source/portable/GCC/ARM_CM4F

Instead of:

    FreeRTOS/Source/portable/RVDS/ARM_CM4F

A PowerShell pre-build script automatically restores missing port
files after STM32CubeMX code regeneration.

    BuildSupport/restore_port.ps1

## Standalone Execution

ARM semihosting caused a HardFault during standalone execution due
to a BKPT 0xAB instruction issued by the ARM C standard library.

The issue was resolved by disabling semihosting and retargeting
standard I/O functions in:

    Core/Src/retarget.c

## Runtime Tracing

SEGGER SystemView is integrated to monitor FreeRTOS execution
through the onboard ST-LINK Virtual COM Port.

| Parameter | Value |
|---|---|
| Peripheral | USART3 |
| Baud rate | 115200 |
| Data bits | 8 |
| Parity | None |
| Stop bits | 1 |
| Transport | Interrupt-based UART |

SystemView can be enabled or disabled in `FreeRTOSConfig.h`:

```c
#define ENABLE_SYSTEMVIEW 1
```

## Known Issues

- SystemView receives FreeRTOS events, but event timestamps remain
  at zero during standalone execution.