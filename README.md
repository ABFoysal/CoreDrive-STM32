# CoreDrive-STM32
Abul Bashar Foysal · Register-level Cortex-M3 library

STM32F103C8T6 offers 64 KiB flash, 20 KiB SRAM, ADC, multiple serial buses and SWD in a manageable LQFP48 footprint. Use reset HSI 8 MHz and default pin mapping. No HAL or vendor startup dependency. See ST RM0008 and DS5319. All examples use 3.3 V logic.

Run ./build.ps1 from PowerShell with the STM32CubeIDE GCC plugin under C:/ST. Program either HEX via SWD at 0x08000000. Startup copies initialized RAM, clears BSS and installs SysTick. The sensor example maps PA4 (0 to VDDA) to TIM2 CH1 PA0 at 1 kHz. Verify about 50% duty at half scale and low/high messages on PA9 every 100 ms (115200 8N1, RX PA10). The loopback example requires PA7 tied to PA6 and should report PASS twice per second. PA5 clocks SPI1 mode 0 at 1 MHz. Use an application-owned GPIO for chip select.

Call io_init before other setup. I2C1 uses PB6/PB7 and external 4.7 kΩ pull-ups to 3.3 V. Only master writes with 7-bit address are supported. Test an acknowledged write on a known peripheral and disconnect it to check timeout. Poll limits are iteration counts, not calibrated time. Reinitialize the bus on error. Calls are single-owner and blocking. SysTick belongs to the scheduler when RTOS is defined.

Host validation with Zig 0.14.1
```
zig cc -DTEST test.c io.c bus.c -o test.exe
./test.exe
```
The mock exercises register selection, field boundaries, ready and timeout paths. It does not emulate silicon side effects or electrical timing.

![Peripheral assignments](pinout.svg)

## Validation evidence

[Local build log](build.log). This revision has not been tested on physical hardware.

### I²C fault handling

The master write path checks bus error, arbitration loss, acknowledge failure and overrun before accepting a ready event. On failure it requests STOP only if SR2 still indicates master ownership. The API returns false on any of these faults or timeout. Reinitialize before retry. Register tests combine error flags with apparently ready bits and verify that a lost master does not request STOP.

## Source checks

Install Python 3.12 or later and a host GCC toolchain or Zig 0.14.1. Run `python verify.py` in this directory. The [GitHub workflow](.github/workflows/checks.yml) runs the same host checks. Hardware verification is separate.
