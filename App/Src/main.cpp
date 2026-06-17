#include "board.hpp"
#include "CommandParser.hpp"
#include "CommandHandler.hpp"

#include <array>
#include <cstdint>

int main()
{
    board::initialize();

    IComm& uart = board::comm();
    ILed& led = board::led();
    CommandParser parser{};
    CommandHandler handler{uart, led};

    const std::array<std::uint8_t, 7> welcome = {'R','E','A','D','Y','\r','\n'};
    uart.send(welcome);

    while(1)
    {
        std::array<std::uint8_t, 1> buf{};
        if (!uart.receive(buf, 1)) {
            continue;
        }

        if (parser.feed(buf[0])) {
            handler.execute(parser.getCommand());
            parser.reset();
        }
    }
}