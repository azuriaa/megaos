#ifndef SYS_GUARD_H
#define SYS_GUARD_H

#include <Arduino.h>

enum ErrCode
{
    SUCCESS = 0,
    ERR_LOW_MEM,
    ERR_SD_FAIL,
    ERR_ETH_FAIL,
    ERR_CMD_UNKNOWN,
    ERR_SCRIPT_DEPTH,
    ERR_FILE_NOT_FOUND
};

int freeSram();
bool checkMemoryGuard();
void reportError(ErrCode err);
unsigned long getUptimeSeconds();

#endif
