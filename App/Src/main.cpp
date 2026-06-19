#include "board.hpp"
#include "CommandParser.hpp"
#include "CommandHandler.hpp"

#include "FreeRTOS.h"
#include "task.h"

#include <array>
#include <cstdint>

namespace {

void UartTask(void* argument)
{
    (void)argument;
    IComm& uart = board::comm();
    ILed& led = board::led();

    CommandParser parser{};
    CommandHandler handler{uart, led};

    const std::array<std::uint8_t, 7> welcome = {'R','E','A','D','Y','\r','\n'};
    uart.send(welcome);
    while (true)
    {
        std::array<std::uint8_t, 1> buf{};

        if (!uart.receive(buf,1 )) {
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
int main()
{
    board::initialize();
       xTaskCreate(
        UartTask,
        "UartTask",
        512,
        nullptr,
        2,
        nullptr
    );

    vTaskStartScheduler();

    while (true)
    {
    }
    
}