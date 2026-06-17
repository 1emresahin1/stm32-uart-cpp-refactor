#include "CommandHandler.hpp"
#include "Protocol.hpp"

#include <array>
#include <cstdint>

CommandHandler::CommandHandler(IComm& comm, ILed& led)
    : m_comm(comm),
      m_led(led)
{}

void CommandHandler::execute(Command command) {
    switch (command) {
        case Command::LedOn:
            m_led.on();
            m_comm.send(protocol::buildResponse(0x01, std::array<std::uint8_t, 1>{0x01}));
            break;

        case Command::LedOff:
            m_led.off();
            m_comm.send(protocol::buildResponse(0x02, std::array<std::uint8_t, 1>{0x00}));
            break;

        case Command::Status:
            m_comm.send(protocol::buildResponse(0x04, std::array<std::uint8_t, 1>{
                m_led.isOn() ? std::uint8_t{0x01} : std::uint8_t{0x00}
            }));
            break;

        case Command::Unknown:
        default:
            m_comm.send(protocol::buildResponse(0xFF, std::array<std::uint8_t, 0>{}));
            break;
    }
}