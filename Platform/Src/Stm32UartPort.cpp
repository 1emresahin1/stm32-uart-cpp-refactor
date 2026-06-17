#include "Stm32UartPort.hpp"

Stm32UartPort::Stm32UartPort(UART_HandleTypeDef& handle)
    : m_handle(handle)
{}

void Stm32UartPort::startListening() {
    HAL_UART_Receive_IT(&m_handle, &m_rxByte, 1);
}

void Stm32UartPort::onByteReceived() {
    m_rxBuffer.push(m_rxByte);
    HAL_UART_Receive_IT(&m_handle, &m_rxByte, 1);
}

void Stm32UartPort::send(std::span<const std::uint8_t> data) {
    HAL_UART_Transmit(
        &m_handle,
        const_cast<std::uint8_t*>(data.data()),
        static_cast<std::uint16_t>(data.size()),
        HAL_MAX_DELAY
    );
}

bool Stm32UartPort::receive(std::span<std::uint8_t> buffer, std::size_t count) {
    if (count > buffer.size()) {
        return false;
    }

    if (m_rxBuffer.available() < count) {
        return false;
    }

    for (std::size_t i = 0; i < count; ++i) {
        if (!m_rxBuffer.pop(buffer[i])) {
            return false;
        }
    }

    return true;
}

bool Stm32UartPort::hasOverflowed() const {
    return m_rxBuffer.overflowed();
}

void Stm32UartPort::clearOverflow() {
    m_rxBuffer.clearOverflow();
}