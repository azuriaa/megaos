#ifndef FS_COMMANDS_H
#define FS_COMMANDS_H

#include "ICommand.h"
#include "fs_sd.h"
#include "Kernel.h"
#include <SD.h>

extern Kernel systemKernel;
extern char cwd[32]; // Diperlukan untuk LsCommand

class LsCommand : public ICommand
{
public:
    const char *getName() const override { return "ls"; }
    void execute(Print &out, char *args) override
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
};

class CatCommand : public ICommand
{
public:
    const char *getName() const override { return "cat"; }
    void execute(Print &out, char *args) override
    {
        if (args)
        {
            if (systemKernel.executeRead(out, args) != VfsErrCode::OK)
            {
                out.println(F("Err: Failed to read"));
            }
        }
        else
        {
            out.println(F("Usage: cat <path>"));
        }
    }
};

class RmCommand : public ICommand
{
public:
    const char *getName() const override { return "rm"; }
    void execute(Print &out, char *args) override
    {
        if (!args)
        {
            out.println(F("Usage: rm <filename>"));
            return;
        }
        if (!mountSD())
            return;
        if (SD.remove(args))
        {
            out.println(F("OK"));
        }
        else
        {
            out.println(F("Err: Failed to remove"));
        }
    }
};

#endif
