#ifndef SYSTEM_COMMANDS_H
#define SYSTEM_COMMANDS_H

#include "ICommand.h"
#include "sys_guard.h"

class UnameCommand : public ICommand {
public:
    const char* getName() const override { return "uname"; }
    void execute(Print& out, char* args) override {
        out.println(F("Mega OS++ v1.0 (OOP Architecture)"));
    }
};

class UptimeCommand : public ICommand {
public:
    const char* getName() const override { return "uptime"; }
    void execute(Print& out, char* args) override {
        out.print(F("Uptime: "));
        out.print(getUptimeSeconds());
        out.println(F("s"));
    }
};

class MemCommand : public ICommand {
public:
    const char* getName() const override { return "mem"; }
    void execute(Print& out, char* args) override {
        out.print(F("Free RAM: "));
        out.println(freeSram());
    }
};

#endif
