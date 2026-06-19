#include "HeartbeatTask.hpp"

#include "board.hpp"

#include "FreeRTOS.h"
#include "task.h"

namespace heartbeat {

void task(void* argument)
{
    (void)argument;

    while (true)
    {
        board::statusLed().on();
        vTaskDelay(pdMS_TO_TICKS(500));

        board::statusLed().off();
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

}