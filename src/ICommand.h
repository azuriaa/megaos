#ifndef ICOMMAND_H
#define ICOMMAND_H

#include <Print.h>

class ICommand {
public:
    virtual ~ICommand() {}
    virtual const char* getName() const = 0;
    virtual void execute(Print& out, char* args) = 0;
};

#endif
