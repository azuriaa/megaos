#ifndef SHELL_H
#define SHELL_H

#include "ICommand.h"
#include <string.h>

class Shell {
private:
    static const int MAX_COMMANDS = 32;
    ICommand* _commands[MAX_COMMANDS];
    int _cmdCount = 0;

public:
    void registerCommand(ICommand* cmd) {
        if (_cmdCount < MAX_COMMANDS) {
            _commands[_cmdCount++] = cmd;
        }
    }

    void execute(char* line, Print& out) {
        char* cmdName = strtok(line, " \t\r\n");
        char* args = strtok(NULL, "");
        if (!cmdName) return;

        for (int i = 0; i < _cmdCount; i++) {
            if (strcmp(cmdName, _commands[i]->getName()) == 0) {
                _commands[i]->execute(out, args);
                return;
            }
        }
        out.println(F("Err: Unknown command"));
    }
};

#endif
