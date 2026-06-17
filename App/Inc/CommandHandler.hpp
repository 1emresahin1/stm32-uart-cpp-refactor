#pragma once

#include "IComm.hpp"
#include "ILed.hpp"
#include "CommandParser.hpp"

class CommandHandler {
public:
    CommandHandler(IComm& comm, ILed& led);

    void execute(Command command);

private:
    IComm& m_comm;
    ILed& m_led;
};