#ifndef EEPROM_DEVICE_H
#define EEPROM_DEVICE_H

#include "IVfsDevice.h"
#include <EEPROM.h>

class EepromDevice : public IVfsDevice
{
public:
    VfsErrCode read(Print &out, const char *path) override
    {
        int addr = atoi(path + 1);
        if (addr < 0 || addr >= EEPROM.length())
            return VfsErrCode::NOT_FOUND;

        out.println(EEPROM.read(addr));
        return VfsErrCode::OK;
    }

    VfsErrCode write(Print &out, const char *path, const char *data) override
    {
        int addr = atoi(path + 1);
        if (addr < 0 || addr >= EEPROM.length())
            return VfsErrCode::INVALID_COMMAND;

        EEPROM.write(addr, (byte)atoi(data));
        return VfsErrCode::OK;
    }

    const char *getPrefix() const override
    {
        return "/eeprom";
    }
};

#endif
