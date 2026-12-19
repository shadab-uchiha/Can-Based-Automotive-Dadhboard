# CAN-Based Automotive Dashboard (Software Simulation)

An Embedded C learning project that demonstrates how CAN message IDs and data bytes represent vehicle speed, RPM, gear and indicators.

**Status: PC simulation and unit tests verified with GCC. Physical CAN communication and STM32 hardware have not been tested.**

## How it works

```text
Simulated ECU -> CAN frame -> Frame decoder -> Dashboard
```

1. Enter sample vehicle values.
2. Pack them into simulated CAN frames.
3. Check the ID, data length and value range.
4. Decode the bytes and update the dashboard.

| Signal | CAN ID | DLC | Valid values |
| --- | --- | --- | --- |
| Speed | 0x100 | 2 | 0-200 km/h |
| RPM | 0x102 | 2 | 0-6000 |
| Gear | 0x101 | 1 | 0=N, 1-5=forward, 6=reverse |
| Indicator | 0x103 | 1 | 0=OFF, 1=LEFT, 2=RIGHT, 3=HAZARD |

These are example IDs, not a real vehicle's CAN database.

## Run the demo

With GCC installed, run from the project folder:

```sh
gcc -std=c11 -Wall -Wextra -Werror -pedantic dashboard.c pc_main.c -o dashboard
./dashboard
```

On Windows, run `dashboard.exe` (or `.\dashboard.exe` in PowerShell).

Enter `55 3000 3 1`.

Actual output from the GCC test run on 19 Dec 2026:

```text
Simulated CAN frames:
ID: 0x100 | DLC: 2 | Data: 37 00
ID: 0x102 | DLC: 2 | Data: B8 0B
ID: 0x101 | DLC: 1 | Data: 03
ID: 0x103 | DLC: 1 | Data: 01
Speed: 55 km/h | RPM: 3000 | Gear: 3 | Indicator: LEFT
```

RPM 3000 is 0x0BB8 in hexadecimal. The low byte B8 is stored first, then the high byte 0B. The decoder combines them using `data[0] | (data[1] << 8)`.

## Verification

```sh
gcc -std=c11 -Wall -Wextra -Werror -pedantic dashboard.c test.c -o test
./test
```

Result: `All dashboard tests passed.`

| Check | Result |
| --- | --- |
| Valid speed, RPM, gear and indicator | Pass |
| Maximum values: 200 km/h, 6000 RPM | Pass |
| Invalid speed, RPM, gear and indicator | Rejected |
| Incorrect data length and unknown ID | Rejected |

### Windows GCC compilation and execution

Actual Command Prompt screenshot from 19 Dec 2026 showing successful compilation, simulated CAN frame output, and invalid input rejection.

![Windows GCC compilation and dashboard execution](pc-compile-run.webp)

### Unit test results

Actual Command Prompt screenshot showing successful compilation with strict warnings and all dashboard tests passing.

![Windows GCC unit test results](unit-test-results.webp)

This evidence verifies software logic only, not a physical CAN bus.

## Main source files

| File | Purpose |
| --- | --- |
| dashboard.h | CAN frame and dashboard structures |
| dashboard.c | Pack, validate and decode messages |
| pc_main.c | Simulated sender and terminal display |
| test.c | Unit tests |

## Optional hardware reference

`can.c`, `can.h` and `stm32_main.c` are an **untested STM32F103 CMSIS internal loopback example**. They are not required for the PC demo. To try them, use an STM32F103 CMSIS project with correct startup and linker files, an 8 MHz HSI clock and APB clocks undivided. UART output uses PA9 at 9600 baud, 8N1. Include dashboard.c and dashboard.h, but not the PC main or test file.

The STM32L432KC does not have an integrated CAN controller. A compatible external CAN controller (e.g. MCP2515) and transceiver are needed to implement physical CAN communication on that board. Internal loopback alone does not verify a physical CAN bus.

## Concepts covered

- CAN standard ID, DLC and payload
- C structures, arrays and pointers
- Bit masking, shifting and little-endian data
- Input validation and unit testing

Project idea inspired by [original dashboard reference](https://github.com/ManishkumarR-cloud/Can-Based-Automotive-Dadhboard). This is a separately written learning implementation. STM32F103 register reference: STMicroelectronics RM0008, bxCAN chapter.
