# CoreDrive-STM32 · STM32 peripheral interfaces

Two small applications illustrate how an analog input controls PWM and how an SPI loopback checks the serial data path.

**STM32F103C8T6 · Arm GNU · Embedded C**

![Register-level signal paths for the two independent builds.](Images/signal-path.svg)

*Register-level signal paths for the two independent builds.*

## Results

The linked program text occupies 967 bytes for the sensor example and 810 bytes for loopback. Host tests check peripheral selection, timeouts and the response to lost I²C arbitration.

![Default assignments on 3.3 V logic. Use an external jumper for loopback.](Hardware/pinout.svg)

*Default assignments on 3.3 V logic. Use an external jumper for loopback.*

## Key specifications

| Parameter | Design basis |
|---|---|
| Clock | 8 MHz HSI, 1 ms time base |
| Sensor example | PA4 ADC to PA0 PWM at 1 kHz |
| SPI example | PA5 clock at 1 MHz, PA7 connected to PA6 |
| Reporting | USART1 at 115200 baud |

## Working principle

The sensor example scales the ADC code into timer duty. Half-scale input should give roughly 50% duty. The loopback example compares transmitted and received bytes. The I²C write path checks fault flags before accepting ready status and requests STOP only while it owns the bus.

## Engineering files

[Driver API](Firmware/drivers.h) · [Bus code](Firmware/bus.c) · [Examples](Firmware/demo.c) · [Register tests](Tests/test.c) · [Build sizes](Results/build.log)

[Build configuration](Firmware/build.ps1) · [Host tests](Tests/) · [interface limits](Hardware/interfaces.md)

[Reproduction instructions](Docs/reproduce.md) · [Automated checks](.github/workflows/checks.yml)

## Verification and limitations

Both ARM targets compile and the register mock tests pass. The figures are interface diagrams. ADC accuracy, waveform timing and electrical bus behavior still need a target board.
