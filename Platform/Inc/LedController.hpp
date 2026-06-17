#pragma once

#include "ILed.hpp"
#include "main.h"
#include <cstdint>

class LedController : public ILed {
public:
    LedController(GPIO_TypeDef& port, std::uint16_t pin);

    void on() override;
    void off() override;
    bool isOn() const override;

private:
    GPIO_TypeDef& m_port;
    std::uint16_t m_pin;
    bool m_isOn;
};