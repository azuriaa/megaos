#ifndef SCRIPT_ENGINE_H
#define SCRIPT_ENGINE_H

#include <Arduino.h>
#include <Print.h>
#include <SD.h>
#include "IVfsDevice.h"

class ScriptEngine
{
private:
    bool _running;
    bool _abort;

    void processLine(char *line, Print &out, File &file)
    {
        // Tokenizing and command execution
        char *cmd = strtok(line, " \t\r\n");
        if (!cmd || cmd[0] == '#')
            return; // Empty or comment

        if (strcmp(cmd, "if") == 0)
        {
            // Simplified condition: if [ 1 ]
            char *cond = strtok(NULL, "[] \t\r\n");
            if (cond && strcmp(cond, "1") != 0)
            {
                // Skip next block if condition false (basic implementation)
                while (file.available())
                {
                    char c = file.read();
                    if (c == '}')
                        break;
                }
            }
        }
        else if (strcmp(cmd, "loop") == 0)
        {
            char *countStr = strtok(NULL, " \t\r\n");
            int count = atoi(countStr);
            uint32_t startPos = file.position();

            for (int i = 0; i < count && !_abort; i++)
            {
                file.seek(startPos);
                // Execute block until '}'
                char lineBuf[64];
                int p = 0;
                while (file.available())
                {
                    char c = file.read();
                    if (c == '}')
                        break;
                    if (c == '\n' || c == '\r')
                    {
                        lineBuf[p] = '\0';
                        if (p > 0)
                            processLine(lineBuf, out, file);
                        p = 0;
                    }
                    else if (p < 63)
                    {
                        lineBuf[p++] = c;
                    }
                }
            }
        }
        else
        {
            // Pass standard command to shell handler
            executeLine(line, out);
        }
    }

public:
    ScriptEngine() : _running(false), _abort(false) {}

    void abort() { _abort = true; }

    // Sesuaikan definisi executeLine agar tidak lagi murni virtual
    void executeLine(char *line, Print &out)
    {
        // Implementasi logika eksekusi perintah di sini
        // (Seperti yang ada di shell.cpp)
    }

    void execute(const char *filename, Print &out)
    {
        _running = true;
        _abort = false;

        File file = SD.open(filename, FILE_READ);
        if (!file)
        {
            out.println(F("Err: Script not found"));
            _running = false;
            return;
        }

        char buffer[64];
        int pos = 0;
        while (file.available() && !_abort)
        {
            char c = file.read();
            if (c == '\n' || c == '\r')
            {
                if (pos > 0)
                {
                    buffer[pos] = '\0';
                    processLine(buffer, out, file);
                    pos = 0;
                }
            }
            else if (pos < 63)
            {
                buffer[pos++] = c;
            }
        }

        file.close();
        _running = false;
        if (_abort)
            out.println(F("\n[!] Script aborted."));
    }
};

#endif
