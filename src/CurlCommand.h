#ifndef CURL_COMMAND_H
#define CURL_COMMAND_H

#include "ICommand.h"
#include <Ethernet.h>
class CurlCommand : public ICommand
{
public:
    const char *getName() const override { return "curl"; }
    void execute(Print &out, char *args) override
    {
        char *method = strtok(args, " ");
        char *host = strtok(NULL, " ");
        char *path = strtok(NULL, " ");
        char *body = strtok(NULL, "\r\n");

        if (!method || !host || !path)
        {
            out.println(F("Usage: curl <GET|POST> <host> <path> [body]"));
            return;
        }

        EthernetClient client;
        if (client.connect(host, 80))
        {
            client.print(method);
            client.print(F(" "));
            client.print(path);
            client.println(F(" HTTP/1.0"));
            client.print(F("Host: "));
            client.println(host);
            client.println(F("User-Agent: MegaOS/0.1"));
            if (body)
            {
                client.println(F("Content-Type: application/json"));
                client.print(F("Content-Length: "));
                client.println(strlen(body));
                client.println();
                client.println(body);
            }
            else
            {
                client.println();
            }

            unsigned long timeout = millis();
            bool headerParsed = false;
            while (client.connected())
            {
                if (client.available())
                {
                    char c = client.read();
                    if (!headerParsed && c == 'H')
                    {
                        for (int i = 0; i < 6; i++)
                            client.read();
                        char ver = client.read();
                        if (ver != '0')
                        {
                            out.println(F("\n[ERR] Server version mismatch (HTTP/1.0 only)"));
                            client.stop();
                            return;
                        }
                        headerParsed = true;
                    }
                    out.write(c);
                    timeout = millis();
                }
                if (millis() - timeout > 5000)
                    break;
            }
            client.stop();
        }
        else
        {
            out.println(F("[ERR] Connection failed"));
        }
    }
};

#endif
