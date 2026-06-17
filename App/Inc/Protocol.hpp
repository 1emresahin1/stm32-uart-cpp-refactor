#pragma once

#include "Crc16.hpp"

#include <array>
#include <cstdint>
#include <cstddef>
#include <span>

namespace protocol {

    constexpr std::uint8_t HEADER = 0xAA;
    constexpr std::size_t  CRC_SIZE = 2;

    template<std::size_t N>
    constexpr std::array<std::uint8_t, N + 5> buildResponse(
        std::uint8_t cmd,
        const std::array<std::uint8_t, N>& data)
    {
        std::array<std::uint8_t, N + 5> frame{};
        frame[0] = HEADER;
        frame[1] = static_cast<std::uint8_t>(1 + N);
        frame[2] = cmd;

        for (std::size_t i = 0; i < N; ++i) {
            frame[3 + i] = data[i];
        }

        std::uint16_t crcVal = crc::calc(
            std::span<const std::uint8_t>(frame.data(), 3 + N)
        );

        frame[3 + N]     = static_cast<std::uint8_t>(crcVal & 0xFF);
        frame[3 + N + 1] = static_cast<std::uint8_t>(crcVal >> 8);

        return frame;
    }

}