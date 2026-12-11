#include "vfs.h"
#include <SD.h>
#include <EEPROM.h>
#include <string.h>

void vfs_cat(Print &out, const char *path)
{
    if (strncmp(path, "/dev/eeprom", 11) == 0)
    {
        // Cek apakah ada offset spesifik
        if (path[11] == '/')
        {
            int addr = atoi(path + 12);
            out.println(EEPROM.read(addr));
        }
        else
        {
            // Dump EEPROM sebagai teks (bukan hex)
            for (int i = 0; i < 256; i++)
            {
                char c = EEPROM.read(i);
                // Tampilkan karakter jika printable, jika tidak tampilkan '.'
                if (c >= 32 && c <= 126)
                    out.write(c);
                else
                    out.print(F("."));
            }
            out.println();
        }
    }
    else if (strncmp(path, "/gpio/", 6) == 0)
    {
        int pin = atoi(path + 6);
        out.println(digitalRead(pin));
    }
    else
    {
        File f = SD.open(path);
        if (f)
        {
            while (f.available())
                out.write(f.read());
            f.close();
        }
        else
        {
            out.println(F("Err: File/Path not found"));
        }
    }
}

void vfs_write(Print &out, const char *path, const char *data)
{
    if (strncmp(path, "/dev/eeprom", 11) == 0)
    {
        for (int i = 0; i < strlen(data); i++)
            EEPROM.update(i, data[i]);
        out.println(F("OK"));
    }
    else if (strncmp(path, "/gpio/", 6) == 0)
    {
        int pin = atoi(path + 6);
        digitalWrite(pin, atoi(data) > 0 ? HIGH : LOW);
        out.println(F("OK"));
    }
    else
    {
        File f = SD.open(path, FILE_WRITE);
        if (f)
        {
            f.print(data);
            f.close();
            out.println(F("OK"));
        }
        else
        {
            out.println(F("Err: Cannot write to path"));
        }
    }
}
