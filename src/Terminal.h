#ifndef TERMINAL_H
#define TERMINAL_H

#include <Print.h>

class Terminal
{
private:
    Print &_output;
    bool _echo;

public:
    Terminal(Print &output) : _output(output), _echo(true) {}

    void setEcho(bool echo) { _echo = echo; }

    // Add write method to support generic Print
    size_t write(uint8_t c) { return _output.write(c); }

    void print(const __FlashStringHelper *f) { _output.print(f); }
    void print(const char *s) { _output.print(s); }
    void print(int n) { _output.print(n); }
    void println(const __FlashStringHelper *f) { _output.println(f); }
    void println(const char *s) { _output.println(s); }

    void prompt()
    {
        _output.print(F("user@megaos:/$ "));
    }

    void handleBackspace(char *buf, int &pos)
    {
        if (pos > 0)
        {
            pos--;
            if (_echo)
            {
                _output.print(F("\b \b"));
            }
        }
    }
};

#endif
