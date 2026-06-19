#pragma once

#include "IComm.hpp"
#include "ILed.hpp"

namespace board {
    void initialize();
    IComm& comm();
    ILed& led();
    ILed& statusLed();
}