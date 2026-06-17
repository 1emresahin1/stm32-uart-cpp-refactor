#pragma once

#include <cstddef>
#include <cstdint>
#include <span>

class IComm {
public:
    virtual void send(std::span<const std::uint8_t> data) = 0;
    virtual bool receive(std::span<std::uint8_t> buffer, std::size_t count) = 0;
    virtual ~IComm() = default;
};