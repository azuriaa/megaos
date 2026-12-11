#include "net_eth.h"
#include "shell.h"
#include "fs_sd.h"
#include "sys_guard.h"
#include "mini_curl.h"
#include <SPI.h>
#include <Ethernet.h>

// MAC address for Ethernet shield
byte mac[] = {0xDE, 0xAD, 0xBE, 0xEF, 0xFE, 0xED};
EthernetServer telnetServer(23);

void cmd_ifconfig(Print &out)
{
    IPAddress ip = Ethernet.localIP();
    out.print(F("IP: "));
    out.println(ip);
}

void cmd_tcpcheck(Print &out)
{
    char *host = strtok(NULL, " ");
    char *portStr = strtok(NULL, " ");
    if (!host || !portStr)
        return;

    out.print(F("Connecting to "));
    out.print(host);
    out.print(F(":"));
    out.println(portStr);
}

void cmd_curl(Print &out)
{
    char *method = strtok(NULL, " ");
    char *host = strtok(NULL, " ");
    char *path = strtok(NULL, " ");
    char *body = strtok(NULL, "\r\n");

    if (!method || !host || !path)
    {
        out.println(F("Usage: curl <GET|POST|PUT|DELETE> <host> <path> [body]"));
        return;
    }

    performCurl(out, method, host, path, body);
}

void cmd_ping(Print &out)
{
    char *host = strtok(NULL, " ");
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
        unsigned long end = millis();
        out.print(F("Reply from "));
        out.print(host);
        out.print(F(": time="));
        out.print(end - start);
        out.println(F("ms"));
        client.stop();
    }
    else
    {
        out.println(F("Request timed out."));
    }
}
