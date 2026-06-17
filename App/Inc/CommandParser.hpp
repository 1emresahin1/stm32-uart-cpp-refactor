#pragma once

#include "Crc16.hpp"
#include "Protocol.hpp"

#include <array>
#include <cstddef>
#include <cstdint>

enum class Command : std::uint8_t {
    LedOn   = 0x01,
    LedOff  = 0x02,
    Status  = 0x04,
    Unknown = 0xFF
};

enum class ParserState : std::uint8_t {
    WaitingHeader,
    WaitingLength,
    WaitingPayload,
    WaitingCrc,
    FrameReady
};

class CommandParser {
public:
    bool feed(std::uint8_t byte);
    Command getCommand() const;
    void reset();

private:
    static constexpr std::size_t FrameSize = 36;

    // Frame format:
    // [HEADER][LENGTH][COMMAND + DATA...][CRC_LO][CRC_HI]
    //
    // LENGTH is the number of payload bytes.
    // The payload must contain at least one byte because COMMAND is required.
    static constexpr std::size_t MaxPayloadSize =
        FrameSize - 1 - 1 - protocol::CRC_SIZE;

private:
    Command resolveCommand(std::uint8_t cmdByte) const;
    bool validateAndExtract();

private:
    ParserState m_state = ParserState::WaitingHeader;

    std::array<std::uint8_t, FrameSize> m_frame{};

    std::size_t m_index = 0;
    std::uint8_t m_length = 0;
    std::uint8_t m_received = 0;

    Command m_command = Command::Unknown;
};