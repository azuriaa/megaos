#ifndef NET_COMMANDS_H
#define NET_COMMANDS_H

#include "ICommand.h"
#include <Ethernet.h>

class IfconfigCommand : public ICommand
{
public:
    const char *getName() const override { return "ifconfig"; }
    void execute(Print &out, char *args) override
    {
        out.print(F("IP: "));
        out.println(Ethernet.localIP());
    }
};

class PingCommand : public ICommand
{
public:
    const char *getName() const override { return "ping"; }
    void execute(Print &out, char *args) override
    {
        char *host = strtok(args, " ");
        if (!host)
        {
            out.println(F("Usage: ping <host>"));
            return;
        }
        EthernetClient client;
        out.print(F("PING "));
        out.print(host);
        out.println(F("..."));
        unsigned long start = millis();
        if (client.connect(host, 80))
        {
            out.print(F("Reply from "));
            out.print(host);
            out.print(F(": time="));
            out.print(millis() - start);
            out.println(F("ms"));
            client.stop();
        }
        else
        {
            out.println(F("Request timed out."));
        }
    }
};

#endif
