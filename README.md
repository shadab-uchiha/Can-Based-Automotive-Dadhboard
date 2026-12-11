# CAN Based Automotive Dashboard

A small Embedded C learning project for automotive CAN communication.
It shows speed, RPM, gear and indicator status on a terminal.

## Project status

- PC simulation and dashboard unit tests: built and tested with GCC.
- STM32F103 firmware: CMSIS register-level silent-loopback example.
  Hardware build and flash testing have not been performed.
- Not a production dashboard. Inputs are simulated, not vehicle measurements.

## How it works

The simulated ECU packs a value into a CAN frame. The dashboard checks the
message ID and length, decodes the bytes and updates the correct variable.

| Signal | CAN ID | Bytes | Range |
|---|---|---|---|
| Speed | 0x100 | 2 | 0-200 km/h |
| Gear | 0x101 | 1 | 0=N, 1-5=forward, 6=reverse |
| RPM | 0x102 | 2 | 0-6000 |
| Indicator | 0x103 | 1 | 0=OFF, 1=LEFT, 2=RIGHT, 3=HAZARD |

Two-byte values use little-endian order: the low byte is sent first.
For example, RPM 3000 (0x0BB8) is sent as B8 0B.

## Files

- dashboard.c and .h: frame packing and dashboard logic.
- pc_main.c: interactive simulation.
- test.c: input and frame validation tests.
- stm32_main.c: UART display and CAN demo data.
- can.c and .h: simple bxCAN register driver.

## Run on a PC

From the project root with GCC installed:

```sh
gcc -std=c11 -Wall -Wextra dashboard.c pc_main.c -o dashboard
./dashboard
```

Enter `55 3000 3 1` and press Enter:

```text
Speed: 55 km/h | RPM: 3000 | Gear: 3 | Indicator: LEFT
```

Run tests:

```sh
gcc -std=c11 -Wall -Wextra dashboard.c test.c -o test
./test
```

## Test output

Actual output from the PC simulation and C unit tests.

![PC simulation and unit test output](pc-test-output.png)

This verifies the simulated dashboard logic only; STM32 hardware testing is pending.

## Try on STM32F103

1. Create a blank CMSIS/register-level STM32F103 project in STM32CubeIDE
   with the correct startup file, linker script and CMSIS headers for the chip.
2. Copy dashboard.c, dashboard.h, can.c, can.h and stm32_main.c into the project.
   Add the source folder to the compiler include paths. Do not include pc_main.c or test.c.
3. Keep the reset HSI 8 MHz clock, APB1 and APB2 undivided. Do not run a
   generated HAL clock or peripheral configuration.
4. Build and flash. For output, use a 3.3 V USB-UART adapter: PA9 to adapter RX
   and common GND. Open a 9600 baud, 8N1 serial terminal.
5. CAN silent loopback sends and receives frames internally; no transceiver
   or vehicle connection is needed for this example.

The NUCLEO-L432KC has no built-in CAN peripheral. For that board, an external
SPI CAN controller (such as MCP2515) with suitable 3.3 V logic and a CAN
transceiver would require a different driver. The PC simulation works now
without buying hardware.

## What to learn

- Structures, arrays and pointers.
- Bit shifts and masking to encode/decode numeric signals.
- CAN identifiers, data length and receive validation.
- RCC, bxCAN mailbox registers and UART.
- Debugging with internal loopback.

## Reference

Project idea inspired by [ManishkumarR-cloud/Can-Based-Automotive-Dadhboard](https://github.com/ManishkumarR-cloud/Can-Based-Automotive-Dadhboard).
This is a separately written learning implementation, not a copy of its PIC
source code. Register reference: STMicroelectronics RM0008, bxCAN chapter.
