#include "FreeRTOS.h"
#include "task.h"

#include <array>
#include <cstdint>

#include "board.hpp"
#include "AppTasks.hpp"

int main()
{
    board::initialize();

    app::startTasks();

    vTaskStartScheduler();

    while (true)
    {
    }
}