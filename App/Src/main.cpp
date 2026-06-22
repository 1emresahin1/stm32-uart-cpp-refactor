#include "board.hpp"
#include "AppTasks.hpp"

#include "FreeRTOS.h"
#include "task.h"

int main()
{
    board::initialize();

    app::startTasks();

    vTaskStartScheduler();

    while (true)
    {
    }
}