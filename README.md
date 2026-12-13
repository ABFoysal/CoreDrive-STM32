# CoreDrive-STM32 · Bare-metal STM32 peripheral drivers

Two small applications demonstrate analog-to-PWM control and SPI loopback using direct register access.

## Hardware and software

STM32F103C8T6, 8 MHz HSI, Arm GNU tools from STM32CubeIDE, PowerShell and a 3.3 V serial adapter.

## Working principle

Startup initializes RAM and the time base. The sensor example maps PA4 to the duty of a 1 kHz output on PA0. The second application sends bytes through SPI1 and checks the return.

## System design

For loopback, jumper PA7 to PA6. Observe SCK on PA5 and read PA9 at 115200 8N1. I²C master writes use PB6 and PB7 with external pull-ups. See [interface limits](Hardware/interfaces.md).

## Results

Both applications build independently. Register tests exercise ready flags, timeouts and arbitration loss, including a lost master that must release the bus.

![STM32 peripheral pin assignments](Hardware/pinout.svg)

## Project files

[Driver API](Firmware/drivers.h) · [Bus code](Firmware/bus.c) · [Examples](Firmware/demo.c) · [Register tests](Tests/test.c) · [Build sizes](Results/build.log)

## How to run

Host tests use Python 3.12 and GCC or Zig 0.14.1.

```powershell
python Tests/verify.py
./Firmware/build.ps1
```

The build script looks under `C:/ST`. Select either sensor.hex or loopback.hex in Firmware for SWD programming.

## Validation status and limitations

The mock checks software decisions. Silicon side effects, bus timing and analog accuracy need measurements on the target.

[Automated checks](.github/workflows/checks.yml) · [Tests](Tests/)
