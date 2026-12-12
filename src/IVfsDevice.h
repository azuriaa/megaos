#ifndef IVFS_DEVICE_H
#define IVFS_DEVICE_H

#include <Print.h>

// Gunakan nama yang tidak bertabrakan dengan sys_guard.h
enum class VfsErrCode
{
    OK = 0,
    NOT_FOUND,
    READ_ERROR,
    WRITE_ERROR,
    PERMISSION_DENIED,
    INVALID_COMMAND
};

class IVfsDevice
{
public:
    virtual ~IVfsDevice() {}
    virtual VfsErrCode read(Print &out, const char *path) = 0;
    virtual VfsErrCode write(Print &out, const char *path, const char *data) = 0;
    virtual const char *getPrefix() const = 0;
};

#endif
