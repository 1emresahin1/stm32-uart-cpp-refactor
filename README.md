# STM32 UART C++ Refactor

An STM32 HAL-based UART communication project refactored into a cleaner, layered C++ structure. A PC communicates with an STM32 microcontroller over UART using a binary protocol with CRC16 validation to control an onboard LED.

## Hardware

* Board: STM32 NUCLEO-F303ZE
* MCU: STM32F303ZET6
* UART: USART3 (PD8/TX, PD9/RX) via ST-LINK VCP
* Baud Rate: 38400, 8N1
* LED: User LED LD1 (PB0)

## Project Structure

```
App/                    Application logic
├── Inc/                CommandParser, CommandHandler, Protocol, Crc16
└── Src/                CommandParser, CommandHandler, main

Board/                  Hardware initialization and board-level access
├── Inc/                board.hpp
└── Src/                board.cpp

Platform/               Interfaces and STM32-specific implementations
├── Inc/                IComm, ILed, Stm32UartPort, LedController, RingBuffer
└── Src/                Stm32UartPort, LedController

Core/                   CubeMX generated HAL configuration and startup files
Drivers/                STM32 HAL drivers
tools/                  Python test scripts
```

## Architecture

* App/ — Protocol parsing, command handling, and CRC calculation.
* Board/ — STM32CubeMX-based hardware initialization and access functions for board-level objects.
* Platform/ — Abstract interfaces such as IComm and ILed, and STM32-specific implementations.
* Core/ — CubeMX generated HAL configuration and startup-related files.

The project uses simple factory functions, interface-based abstraction, a state-machine parser, and an interrupt-driven ring buffer.

## Protocol Format

Both directions, PC to STM32 and STM32 to PC, use the same binary frame format:

```
[HEADER][LENGTH][PAYLOAD][CRC_LO][CRC_HI]
```

| Field   | Size    | Description                                                 |
| ------- | ------- | ----------------------------------------------------------- |
| HEADER  | 1 byte  | Always 0xAA                                                 |
| LENGTH  | 1 byte  | Number of payload bytes, command plus optional data         |
| PAYLOAD | N bytes | Command byte followed by optional data                      |
| CRC     | 2 bytes | CRC16-CCITT over header, length, and payload, little-endian |

## Commands

| Byte | Command          | Response Data    |
| ---- | ---------------- | ---------------- |
| 0x01 | LED ON           | 0x01, LED is on  |
| 0x02 | LED OFF          | 0x00, LED is off |
| 0x04 | STATUS           | 0x01 or 0x00     |
| 0xFF | UNKNOWN RESPONSE | No data          |

## Build

The project is built using the STM32 VS Code / CMake workflow.

Typical workflow:

1. Open the project folder in VS Code.
2. Press Ctrl + Shift + P.
3. Select CMake: Build.
4. Choose the desired build preset/configuration if prompted.

The project requires a C++20 compatible ARM toolchain, such as arm-none-eabi-g++.

## Flash

Example flash command using STM32CubeProgrammer:

```
STM32_Programmer_CLI -c port=SWD -w "build/Debug/uart_clean_cpp_v2.elf" -rst
```

The exact ELF path may change depending on the selected build configuration.

## Testing

The protocol can be tested using the Python test script. It requires Python 3 and pyserial.

```
pip install pyserial
python tools/uart_test.py
```

The COM port is configured inside the script and may need to be changed depending on the system.

## Current Test Status

The following tests currently pass:

* LED ON / OFF response
* STATUS readback matching the LED state
* Unknown command handling
* Recovery after garbage bytes before a valid frame
* Wrong CRC frame rejection
* 50-cycle toggle stress test with stable UART communication

## Key Implementation Details

* CRC16 table is generated at compile time using consteval.
* Ring buffer has 128 bytes of storage and is used with UART RX interrupt handling.
* Parser processes one byte at a time using a simple state machine: WaitingHeader -> WaitingLength -> WaitingPayload -> WaitingCrc -> FrameReady.
* Board access functions in board.cpp hide concrete STM32 classes from main.cpp.
* Application code mainly works with IComm and ILed interfaces instead of concrete hardware classes.
* Receive function returns false if the requested number of bytes is not available yet.

## Requirements

* STM32 NUCLEO-F303ZE
* STM32 HAL
* C++20 compatible ARM toolchain
* CMake and Ninja
* Python 3 and pyserial
* STM32CubeProgrammer for flashing
