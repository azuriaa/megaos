#include <Arduino.h>
#include "fs_sd.h"
#include "sys_guard.h"
#include "Shell.h"

extern Shell systemShell;

bool sdMounted = false;
char cwd[32] = "/";

bool mountSD()
{
    if (sdMounted)
        return true;
    // Ensure SPI bus is clean
    digitalWrite(PIN_ETH_CS, HIGH);

    if (!SD.begin(PIN_SD_CS))
    {
        reportError(ERR_SD_FAIL);
        return false;
    }
    sdMounted = true;
    return true;
}

void umountSD()
{
    // Arduino SD library doesn't strictly have an "umount" but we can release CS
    sdMounted = false;
    // Just ensure CS is high
    digitalWrite(PIN_SD_CS, HIGH);
}

void runScriptFile(const char *filename, Print &out)
{
    if (!mountSD())
        return;
    File f = SD.open(filename);
    if (!f)
    {
        out.println(F("Err: File Not Found"));
        return;
    }
    static int depth = 0;
    if (depth >= MAX_SCRIPT_DEPTH)
    {
        reportError(ERR_SCRIPT_DEPTH);
        f.close();
        return;
    }
    depth++;

    char line[LINE_BUF_SIZE];
    int pos = 0;
    while (f.available())
    {
        char c = f.read();
        if (c == '\n' || c == '\r')
        {
            if (pos > 0)
            {
                line[pos] = '\0';
                if (line[0] != '#')
                {
                    systemShell.execute(line, out);
                }
                pos = 0;
            }
        }
        else if (pos < LINE_BUF_SIZE - 1)
        {
            line[pos++] = c;
        }
    }
    f.close();
    depth--;
}
