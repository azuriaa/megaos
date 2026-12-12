#include "config.h"
#include "sys_guard.h"
#include "fs_sd.h"
#include <Ethernet.h>
#include "Kernel.h"
#include "SdFileDevice.h"
#include "GpioDevice.h" // Tambahkan ini
#include "AdcDevice.h"  // Tambahkan ini
#include "EepromDevice.h"
#include "Terminal.h"
#include "ScriptEngine.h"
#include "SystemCommands.h"
#include "CurlCommand.h"
#include "NetworkService.h"
#include "FsCommands.h"  // Tambahkan ini
#include "NetCommands.h" // Tambahkan ini
#include "Shell.h"

extern byte mac[];
extern EthernetServer telnetServer;
Kernel systemKernel;
ScriptEngine scriptEngine;
Shell systemShell;

SdFileDevice sdDevice;
GpioDevice gpioDevice; // Tambahkan ini
AdcDevice adcDevice;   // Tambahkan ini
EepromDevice eepromDevice;

void setup()
{
    Serial.begin(9600);

    // Register Devices
    systemKernel.registerDevice(&sdDevice);
    systemKernel.registerDevice(&gpioDevice); // Tambahkan ini
    systemKernel.registerDevice(&adcDevice);  // Tambahkan ini
    systemKernel.registerDevice(&eepromDevice);

    // Register Commands
    static UnameCommand unameCmd;
    static UptimeCommand uptimeCmd;
    static MemCommand memCmd;
    static CurlCommand curlCmd;
    static LsCommand lsCmd;
    static CatCommand catCmd;
    static RmCommand rmCmd;
    static IfconfigCommand ifconfigCmd;
    static PingCommand pingCmd;

    systemShell.registerCommand(&unameCmd);
    systemShell.registerCommand(&uptimeCmd);
    systemShell.registerCommand(&memCmd);
    systemShell.registerCommand(&curlCmd);
    systemShell.registerCommand(&lsCmd);
    systemShell.registerCommand(&catCmd);
    systemShell.registerCommand(&rmCmd);
    systemShell.registerCommand(&ifconfigCmd);
    systemShell.registerCommand(&pingCmd);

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
                    systemShell.execute(telnetBuf, client);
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
    // Check for Ctrl+C (0x03)
    if (Serial.available())
    {
        char c = Serial.peek();
        if (c == 0x03)
        {
            Serial.read(); // Consume
            scriptEngine.abort();
            Serial.println(F("\n[!] Abort signal received."));
        }
    }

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
                systemShell.execute(serialBuf, Serial);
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
