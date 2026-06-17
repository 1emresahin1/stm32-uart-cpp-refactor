#include "LedController.hpp"

LedController::LedController(GPIO_TypeDef& port, std::uint16_t pin)
    : m_port(port),
      m_pin(pin),
      m_isOn(false)
{}

void LedController::on() {
    HAL_GPIO_WritePin(&m_port, m_pin, GPIO_PIN_SET);
    m_isOn = true;
}

void LedController::off() {
    HAL_GPIO_WritePin(&m_port, m_pin, GPIO_PIN_RESET);
    m_isOn = false;
}

bool LedController::isOn() const {
    return m_isOn;
}