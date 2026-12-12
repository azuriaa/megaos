#ifndef KERNEL_H
#define KERNEL_H

#include "IVfsDevice.h"
#include <string.h>

class Kernel
{
private:
    static const int MAX_DEVICES = 5;
    IVfsDevice *_devices[MAX_DEVICES];
    int _deviceCount = 0;

public:
    Kernel() : _deviceCount(0)
    {
        for (int i = 0; i < MAX_DEVICES; i++)
            _devices[i] = nullptr;
    }

    bool registerDevice(IVfsDevice *dev)
    {
        if (_deviceCount < MAX_DEVICES)
        {
            _devices[_deviceCount++] = dev;
            return true;
        }
        return false;
    }

    VfsErrCode executeRead(Print &out, const char *path)
    {
        for (int i = 0; i < _deviceCount; i++)
        {
            const char *prefix = _devices[i]->getPrefix();
            if (strncmp(path, prefix, strlen(prefix)) == 0)
            {
                return _devices[i]->read(out, path + strlen(prefix));
            }
        }
        return VfsErrCode::NOT_FOUND;
    }

    VfsErrCode executeWrite(Print &out, const char *path, const char *data)
    {
        for (int i = 0; i < _deviceCount; i++)
        {
            const char *prefix = _devices[i]->getPrefix();
            if (strncmp(path, prefix, strlen(prefix)) == 0)
            {
                return _devices[i]->write(out, path + strlen(prefix), data);
            }
        }
        return VfsErrCode::NOT_FOUND;
    }
};

#endif
