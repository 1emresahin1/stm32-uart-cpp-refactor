#pragma once

class ILed {
public:
    virtual void on() = 0;
    virtual void off() = 0;
    virtual bool isOn() const = 0;
    virtual ~ILed() = default;
};