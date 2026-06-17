#pragma once

#include "IComm.hpp"
#include "RingBuffer.hpp"
#include "main.h"

class Stm32UartPort : public IComm {
public:
    explicit Stm32UartPort(UART_HandleTypeDef& handle);

    void send(std::span<const std::uint8_t> data) override;
    bool receive(std::span<std::uint8_t> buffer, std::size_t count) override;

    void startListening();
    void onByteReceived();

    bool hasOverflowed() const;
    void clearOverflow();

private:
    UART_HandleTypeDef& m_handle;
    RingBuffer<128> m_rxBuffer;
    std::uint8_t m_rxByte = 0;
};