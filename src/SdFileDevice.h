#ifndef SD_DEVICE_H
#define SD_DEVICE_H

#include "IVfsDevice.h"
#include <SD.h>

class SdFileDevice : public IVfsDevice
{
public:
    VfsErrCode read(Print &out, const char *path) override
    {
        File file = SD.open(path, FILE_READ);
        if (!file)
            return VfsErrCode::NOT_FOUND;

        while (file.available())
        {
            out.write(file.read());
        }
        file.close();
        return VfsErrCode::OK;
    }

    VfsErrCode write(Print &out, const char *path, const char *data) override
    {
        File file = SD.open(path, FILE_WRITE);
        if (!file)
            return VfsErrCode::WRITE_ERROR;

        file.print(data);
        file.close();
        return VfsErrCode::OK;
    }

    const char *getPrefix() const override
    {
        return "/sd";
    }
};

#endif
