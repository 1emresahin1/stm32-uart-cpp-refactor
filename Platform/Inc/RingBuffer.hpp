#pragma once

#include <array>
#include <cstdint>
#include <cstddef>

template<std::size_t Size>
class RingBuffer {
    static_assert(Size > 1, "RingBuffer size must be greater than 1");

public:
    bool push(std::uint8_t byte) {
        if (full()) {
            m_overflow = true;
            return false;
        }

        m_data[m_writeIndex] = byte;
        m_writeIndex = next(m_writeIndex);
        return true;
    }

    bool pop(std::uint8_t& byte) {
        if (empty()) {
            return false;
        }

        byte = m_data[m_readIndex];
        m_readIndex = next(m_readIndex);
        return true;
    }

    bool empty() const {
        return m_readIndex == m_writeIndex;
    }

    bool full() const {
        return next(m_writeIndex) == m_readIndex;
    }

    std::size_t available() const {
        const auto write = m_writeIndex;
        const auto read = m_readIndex;

        if (write >= read) {
            return write - read;
        }

        return Size - read + write;
    }

    std::size_t capacity() const {
        return Size - 1;
    }

    bool overflowed() const {
        return m_overflow;
    }

    void clearOverflow() {
        m_overflow = false;
    }

private:
    static constexpr std::size_t next(std::size_t index) {
        return (index + 1) % Size;
    }

    std::array<std::uint8_t, Size> m_data{};
    volatile std::size_t m_writeIndex = 0;
    volatile std::size_t m_readIndex = 0;
    volatile bool m_overflow = false;
};