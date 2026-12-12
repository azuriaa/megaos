#ifndef GPIO_DEVICE_H
#define GPIO_DEVICE_H

#include "IVfsDevice.h"
#include <Arduino.h>

class GpioDevice : public IVfsDevice
{
public:
    VfsErrCode read(Print &out, const char *path) override
    {
        // Path format expected: "/pinN"
        int pin = atoi(path + 1);
        if (pin < 0 || pin > 70)
            return VfsErrCode::NOT_FOUND;

        int val = digitalRead(pin);
        out.println(val);
        return VfsErrCode::OK;
    }

    VfsErrCode write(Print &out, const char *path, const char *data) override
    {
        // Path format expected: "/pinN"
        int pin = atoi(path + 1);
        if (pin < 0 || pin > 70)
            return VfsErrCode::INVALID_COMMAND;

        int val = atoi(data);
        digitalWrite(pin, val ? HIGH : LOW);
        return VfsErrCode::OK;
    }

    const char *getPrefix() const override
    {
        return "/gpio";
    }
};

#endif
