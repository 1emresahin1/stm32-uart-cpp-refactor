#include "AppTasks.hpp"

#include "UartTask.hpp"
#include "HeartbeatTask.hpp"

#include "FreeRTOS.h"
#include "task.h"

namespace app {

void startTasks()
{
    xTaskCreate(
        uart::task,
        "UartTask",
        512,
        nullptr,
        2,
        nullptr
    );

    xTaskCreate(
        heartbeat::task,
        "Heartbeat",
        128,
        nullptr,
        1,
        nullptr
    );
}

}