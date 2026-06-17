#pragma once

#include <array>
#include <cstdint>
#include <span>
#include <cstddef>

namespace crc {

    consteval std::array<std::uint16_t, 256> makeTable() {
        std::array<std::uint16_t, 256> table{};
        for (std::uint16_t i = 0; i < 256; ++i) {
            std::uint16_t crc = i << 8;
            for (int bit = 0; bit < 8; ++bit) {
                if (crc & 0x8000) {
                    crc = (crc << 1) ^ 0x1021;
                } else {
                    crc = crc << 1;
                }
            }
            table[i] = crc;
        }
        return table;
    }

    constexpr auto TABLE = makeTable();

    constexpr std::uint16_t calc(std::span<const std::uint8_t> data) {
        std::uint16_t crc = 0xFFFF;
        for (auto byte : data) {
            std::uint8_t index = (crc >> 8) ^ byte;
            crc = (crc << 8) ^ TABLE[index];
        }
        return crc;
    }

}