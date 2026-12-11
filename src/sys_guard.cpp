#include "sys_guard.h"
#include "config.h" // Tambahkan ini
#include <Arduino.h>

int freeSram()
{
    extern int __heap_start, *__brkval;
    int v;
    return (int)&v - (__brkval == 0 ? (int)&__heap_start : (int)__brkval);
}

bool checkMemoryGuard()
{
    if (freeSram() < LOW_MEM_THRESHOLD)
    {
        reportError(ERR_LOW_MEM);
        return false;
    }
    return true;
}

void reportError(ErrCode err)
{
    Serial.print(F("Err: "));
    Serial.println(err);
}

unsigned long getUptimeSeconds()
{
    return millis() / 1000;
}
