#include "UartTask.hpp"

#include "board.hpp"
#include "CommandParser.hpp"
#include "CommandHandler.hpp"

#include "FreeRTOS.h"
#include "task.h"

#include <array>
#include <cstdint>

namespace uart {

void task(void* argument)
{
    (void)argument;

    IComm& comm = board::comm();
    ILed& led = board::led();

    CommandParser parser{};
    CommandHandler handler{comm, led};

    const std::array<std::uint8_t, 7> welcome{
        'R', 'E', 'A', 'D', 'Y', '\r', '\n'
    };

    comm.send(welcome);

    while (true)
    {
        std::array<std::uint8_t, 1> buf{};

        if (!comm.receive(buf, 1)) {
            vTaskDelay(pdMS_TO_TICKS(1));
            continue;
        }

        if (parser.feed(buf[0])) {
            handler.execute(parser.getCommand());
            parser.reset();
        }
    }
}

}