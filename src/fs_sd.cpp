#include <Arduino.h>
#include "fs_sd.h"
#include "sys_guard.h"
#include "vfs.h"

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

void cmd_ls(Print &out)
{
    if (!mountSD())
        return;
    File root = SD.open(cwd);
    if (!root)
    {
        out.println(F("Err: File/Dir Not Found"));
        return;
    }
    File entry = root.openNextFile();
    while (entry)
    {
        out.print(entry.name());
        if (entry.isDirectory())
            out.print(F("/"));
        out.println();
        entry.close();
        entry = root.openNextFile();
    }
    root.close();
}

void cmd_pwd(Print &out)
{
    out.println(cwd);
}

void cmd_cd(Print &out)
{
    // Minimal CD implementation
    // For simplicity in this phase, we just support root
    // In a full implementation, you'd parse arguments
    strcpy(cwd, "/");
}

void cmd_cat(Print &out)
{
    char *path = strtok(NULL, " ");
    if (!path)
    {
        out.println(F("Usage: cat <path>"));
        return;
    }
    vfs_cat(out, path);
}

void cmd_echo(Print &out)
{
    char *data = strtok(NULL, " ");
    char *arrow = strtok(NULL, " ");
    char *path = strtok(NULL, " ");

    if (arrow && strcmp(arrow, ">") == 0 && path)
    {
        vfs_write(out, path, data);
    }
    else
    {
        out.println(data);
    }
}
void cmd_mkdir(Print &out)
{
    char *dirname = strtok(NULL, " ");
    if (!dirname)
    {
        out.println(F("Usage: mkdir <dirname>"));
        return;
    }
    if (!mountSD())
        return;
    if (SD.mkdir(dirname))
    {
        out.println(F("OK"));
    }
    else
    {
        out.println(F("Err: Failed to create directory"));
    }
}

void cmd_rm(Print &out)
{
    char *filename = strtok(NULL, " ");
    if (!filename)
    {
        out.println(F("Usage: rm <filename>"));
        return;
    }
    if (!mountSD())
        return;
    if (SD.remove(filename))
    {
        out.println(F("OK"));
    }
    else
    {
        out.println(F("Err: Failed to remove file"));
    }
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
                { // Skip comments
                    executeLine(line, out);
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