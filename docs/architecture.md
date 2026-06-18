# Architecture Overview

This document describes the high-level architecture of the STM32 UART C++ refactor project.

## Main Flow

The application starts from `main.cpp`. The board is initialized first, then the main loop continuously checks for received UART bytes.

    main.cpp
      |
      v
    board::initialize()
      |
      v
    UART interrupt reception starts
      |
      v
    main loop
      |
      v
    CommandParser
      |
      v
    CommandHandler
      |
      +--> IComm
      |      |
      |      v
      |   Stm32UartPort
      |      |
      |      v
      |   STM32 HAL UART
      |
      +--> ILed
             |
             v
          LedController
             |
             v
          STM32 HAL GPIO

## Layer Responsibilities

### App Layer

The application layer contains the protocol-level logic.

Main responsibilities:

- Parse incoming UART frames.
- Validate frame structure and CRC.
- Execute commands.
- Build protocol responses.

Important classes:

- `CommandParser`
- `CommandHandler`
- `Protocol`
- `Crc16`

### Platform Layer

The platform layer defines hardware-independent interfaces and STM32-specific implementations.

Important interfaces:

- `IComm`
- `ILed`

STM32-specific implementations:

- `Stm32UartPort`
- `LedController`

### Board Layer

The board layer connects the generated STM32 initialization code with the application code.

It provides access to board-level objects such as:

- UART communication object
- LED controller object

### Core and Drivers

The `Core` and `Drivers` folders mostly contain STM32CubeMX and STM32 HAL generated code.

These files are kept separate from the application logic to make the project easier to maintain.

## Design Goal

The main design goal is to separate application logic from hardware-specific code.

For example, `CommandHandler` does not directly call STM32 HAL GPIO functions. Instead, it uses the `ILed` interface. This makes the command logic independent from the concrete LED implementation.

This structure follows the basic idea of dependency inversion:

    High-level logic depends on interfaces,
    not directly on low-level hardware code.