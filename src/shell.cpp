#include <Arduino.h>
#include "shell.h"
#include "sys_guard.h"

#include "fs_sd.h"
#include "hw_io.h"
#include "net_eth.h"

char lineBuf[LINE_BUF_SIZE];
int linePos = 0;

typedef void (*CommandFunc)(Print &);

struct Command
{
    const char *name;
    CommandFunc func;
};

void cmd_help(Print &out);
void cmd_uname(Print &out);
void cmd_uptime(Print &out);
void cmd_mem(Print &out);
void cmd_reboot(Print &out);
void cmd_ls(Print &out);
void cmd_pwd(Print &out);
void cmd_cd(Print &out);
void cmd_sh(Print &out);
void cmd_pinmode(Print &out);
void cmd_gpio(Print &out);
void cmd_pwm(Print &out);
void cmd_adc(Print &out);
void cmd_ifconfig(Print &out);
void cmd_tcpcheck(Print &out);
void cmd_ping(Print &out);
void cmd_curl(Print &out);
void cmd_cat(Print &out);
void cmd_mkdir(Print &out);
void cmd_rm(Print &out);
void cmd_echo(Print &out);

const Command commands[] = {
    {"help", cmd_help},
    {"uname", cmd_uname},
    {"uptime", cmd_uptime},
    {"mem", cmd_mem},
    {"reboot", cmd_reboot},
    {"ls", cmd_ls},
    {"pwd", cmd_pwd},
    {"cd", cmd_cd},
    {"sh", cmd_sh},
    {"pinmode", cmd_pinmode},
    {"gpio", cmd_gpio},
    {"pwm", cmd_pwm},
    {"adc", cmd_adc},
    {"ifconfig", cmd_ifconfig},
    {"tcpcheck", cmd_tcpcheck},
    {"ping", cmd_ping},
    {"curl", cmd_curl},
    {"cat", cmd_cat},
    {"mkdir", cmd_mkdir},
    {"rm", cmd_rm},
    {"echo", cmd_echo}};

void shellLoop(Print &out, char *buffer, int &pos)
{
    // This loop is intended to be called by the parent
}

void shellLoop()
{
    // Keep for legacy if needed, or remove if unused.
    // The main loop now handles the logic.
}

void cmd_help(Print &out)
{
    out.println(F("--- Mega OS v0.1 Command Reference ---"));
    out.println(F("System:"));
    out.println(F("  help     : Display this help menu"));
    out.println(F("  uname    : Print OS version and hardware info"));
    out.println(F("  uptime   : Show system uptime in seconds"));
    out.println(F("  mem      : Show current free SRAM memory"));
    out.println(F("  reboot   : Perform a system reboot"));
    out.println(F("FS & I/O:"));
    out.println(F("  ls       : List files in current directory"));
    out.println(F("  pwd      : Show current working directory"));
    out.println(F("  cd       : Change directory"));
    out.println(F("  sh       : Execute a shell script from SD card"));
    out.println(F("  cat      : Display file or VFS path content (/dev/eeprom, /gpio/N)"));
    out.println(F("  mkdir    : Create a new directory"));
    out.println(F("  rm       : Remove a file"));
    out.println(F("  echo     : Print text or write to path (e.g., echo 1 > /gpio/13)"));
    out.println(F("  pinmode  : Set GPIO mode (in, out, pullup)"));
    out.println(F("  gpio     : Digital I/O (read, write, toggle)"));
    out.println(F("  pwm      : Set analog output (0-255)"));
    out.println(F("  adc      : Read analog input (0-1023)"));
    out.println(F("Network:"));
    out.println(F("  ifconfig : Display current network IP configuration"));
    out.println(F("  tcpcheck : Check if a specific TCP port is open"));
    out.println(F("  ping     : Measure latency to a host (TCP Port 80)"));
    out.println(F("  curl     : Perform HTTP (GET/POST/PUT/DELETE) requests"));
    out.println(F("--------------------------------------"));
}

void cmd_uname(Print &out)
{
    out.println(F("Mega OS v0.1 (ATmega2560)"));
}

void cmd_uptime(Print &out)
{
    out.print(F("Uptime: "));
    out.print(getUptimeSeconds());
    out.println(F("s"));
}

void cmd_mem(Print &out)
{
    out.print(F("Free RAM: "));
    out.println(freeSram());
}

void cmd_reboot(Print &out)
{
    out.println(F("Rebooting..."));
    // Simple software reset
    asm volatile("  jmp 0");
}

void cmd_sh(Print &out)
{
    char *arg = strtok(NULL, " \t\r\n");
    if (arg)
        runScriptFile(arg, out);
}

void executeLine(char *line, Print &out)
{
    char *cmd = strtok(line, " \t\r\n");
    if (!cmd)
        return;

    for (const auto &c : commands)
    {
        if (strcmp(cmd, c.name) == 0)
        {
            c.func(out);
            return;
        }
    }
    out.println(F("Err: Unknown command"));
}
