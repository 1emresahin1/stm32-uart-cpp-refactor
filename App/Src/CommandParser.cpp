#include "CommandParser.hpp"

Command CommandParser::resolveCommand(std::uint8_t cmdByte) const {
    switch (static_cast<Command>(cmdByte)) {
        case Command::LedOn:  return Command::LedOn;
        case Command::LedOff: return Command::LedOff;
        case Command::Status: return Command::Status;
        default:              return Command::Unknown;
    }
}

bool CommandParser::validateAndExtract() {
    const std::size_t payloadSize = 2 + m_length;

    std::span<const std::uint8_t> payload(m_frame.data(), payloadSize);
    const std::uint16_t calculatedCrc = crc::calc(payload);

    const std::uint16_t receivedCrc =
        static_cast<std::uint16_t>(m_frame[payloadSize])
      | (static_cast<std::uint16_t>(m_frame[payloadSize + 1]) << 8);

    if (calculatedCrc != receivedCrc) {
        return false;
    }

    m_command = resolveCommand(m_frame[2]);
    return true;
}

bool CommandParser::feed(std::uint8_t byte) {
    switch (m_state) {
        case ParserState::WaitingHeader:
            if (byte == protocol::HEADER) {
                m_frame[0] = byte;
                m_index = 1;
                m_state = ParserState::WaitingLength;
            }
            return false;

        case ParserState::WaitingLength:
            m_length = byte;

            // LENGTH is the number of payload bytes.
            // It must be at least 1 because the command byte is required.
            // The maximum payload size is checked to avoid writing outside m_frame.
            if (m_length == 0 || m_length > MaxPayloadSize) {
                reset();
                return false;
            }

            m_frame[1] = byte;
            m_index = 2;
            m_received = 0;
            m_state = ParserState::WaitingPayload;
            return false;

        case ParserState::WaitingPayload:
            m_frame[m_index] = byte;
            ++m_index;
            ++m_received;

            if (m_received >= m_length) {
                m_received = 0;
                m_state = ParserState::WaitingCrc;
            }

            return false;

        case ParserState::WaitingCrc:
            m_frame[m_index] = byte;
            ++m_index;
            ++m_received;

            if (m_received >= protocol::CRC_SIZE) {
                if (validateAndExtract()) {
                    m_state = ParserState::FrameReady;
                    return true;
                }

                reset();
                return false;
            }

            return false;

        case ParserState::FrameReady:
            return true;
    }

    return false;
}

Command CommandParser::getCommand() const {
    return m_command;
}

void CommandParser::reset() {
    m_state = ParserState::WaitingHeader;
    m_index = 0;
    m_length = 0;
    m_received = 0;
    m_command = Command::Unknown;
}