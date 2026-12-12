#ifndef ADC_DEVICE_H
#define ADC_DEVICE_H

#include "IVfsDevice.h"
#include <Arduino.h>

class AdcDevice : public IVfsDevice
{
public:
    VfsErrCode read(Print &out, const char *path) override
    {
        // Path format: "/AN" (e.g., /A0)
        if (path[0] != 'A')
            return VfsErrCode::INVALID_COMMAND;
        int pin = atoi(path + 1);

        int val = analogRead(A0 + pin);
        out.println(val);
        return VfsErrCode::OK;
    }

    VfsErrCode write(Print &out, const char *path, const char *data) override
    {
        return VfsErrCode::PERMISSION_DENIED; // ADC is read-only
    }

    const char *getPrefix() const override
    {
        return "/adc";
    }
};

#endif
