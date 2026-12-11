#include "config.h"
#include "sys_guard.h"
#include "shell.h"
#include "fs_sd.h"
#include "net_eth.h"
#include <Ethernet.h>

extern byte mac[];
extern EthernetServer telnetServer;

void setup()
{
    Serial.begin(9600);

    // SPI Pin Safety
    pinMode(PIN_MEGA_SS, OUTPUT);
    digitalWrite(PIN_MEGA_SS, HIGH);
    pinMode(PIN_ETH_CS, OUTPUT);
    digitalWrite(PIN_ETH_CS, HIGH);
    pinMode(PIN_SD_CS, OUTPUT);
    digitalWrite(PIN_SD_CS, HIGH);

    // Initialize Network
    Ethernet.begin(mac);
    telnetServer.begin();

    // Welcome Banner
    Serial.println(F("\n"));
    Serial.println(F(" Welcome to Mega OS v0.1 (ATmega2560)"));
    Serial.print(F(" System uptime: "));
    Serial.print(getUptimeSeconds());
    Serial.println(F("s"));
    Serial.print(F(" Memory free: "));
    Serial.print(freeSram());
    Serial.println(F(" bytes"));
    Serial.println(F("------------------------------------------"));

    // Attempt mount and boot
    if (mountSD())
    {
        Serial.println(F("[ OK ] SD Card initialized."));
        runScriptFile("/boot.sh", Serial);
    }
    else
    {
        Serial.println(F("[FAIL] SD Card not detected or mounted."));
    }

    Serial.println(F(" Mega OS ready. Type 'help' for commands."));
    Serial.print(F("user@megaos:/$ "));

    if (!checkMemoryGuard())
    {
        Serial.println(F("Low Memory at boot!"));
    }
}

void telnetLoop()
{
    EthernetClient client = telnetServer.available();
    if (client)
    {
        static char telnetBuf[LINE_BUF_SIZE];
        static int telnetPos = 0;

        while (client.available())
        {
            char c = client.read();
            if (c == '\n' || c == '\r')
            {
                if (telnetPos > 0)
                {
                    telnetBuf[telnetPos] = '\0';
                    executeLine(telnetBuf, client);
                    telnetPos = 0;
                }
            }
            else if (c == 0x08 || c == 0x7F) // Backspace
            {
                if (telnetPos > 0)
                    telnetPos--;
            }
            else if (telnetPos < LINE_BUF_SIZE - 1)
            {
                telnetBuf[telnetPos++] = c;
            }
        }
    }
}

void loop()
{
    if (Serial.available())
    {
        static char serialBuf[LINE_BUF_SIZE];
        static int serialPos = 0;
        char c = Serial.read();

        if (c == '\n' || c == '\r')
        {
            Serial.println();
            if (serialPos > 0)
            {
                serialBuf[serialPos] = '\0';
                executeLine(serialBuf, Serial);
                serialPos = 0;
            }
            Serial.print(F("user@megaos:/$ "));
        }
        else if (c == 0x08 || c == 0x7F) // Backspace
        {
            if (serialPos > 0)
            {
                serialPos--;
                Serial.print(F("\b \b"));
            }
        }
        else if (serialPos < LINE_BUF_SIZE - 1)
        {
            serialBuf[serialPos++] = c;
            Serial.write(c); // Echo back the character
        }
    }

    telnetLoop();
}
