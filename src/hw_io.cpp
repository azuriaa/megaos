#include <Arduino.h>
#include <string.h>
#include "hw_io.h"

void cmd_pinmode(Print &out)
{
    char *pinStr = strtok(NULL, " ");
    char *modeStr = strtok(NULL, " ");
    if (!pinStr || !modeStr)
    {
        out.println(F("Usage: pinmode <pin> <in|out|pullup>"));
        return;
    }

    int pin = atoi(pinStr);
    if (strcmp(modeStr, "in") == 0)
        pinMode(pin, INPUT);
    else if (strcmp(modeStr, "out") == 0)
        pinMode(pin, OUTPUT);
    else if (strcmp(modeStr, "pullup") == 0)
        pinMode(pin, INPUT_PULLUP);
    else
    {
        out.println(F("Err: Invalid mode. Use: in, out, or pullup"));
        return;
    }
    out.println(F("OK"));
}

void cmd_gpio(Print &out)
{
    char *op = strtok(NULL, " ");
    char *pinStr = strtok(NULL, " ");
    char *valStr = strtok(NULL, " ");

    if (!op || !pinStr)
    {
        out.println(F("Usage: gpio <read|write|toggle> <pin> [value]"));
        return;
    }

    int pin = atoi(pinStr);
    // Pin validation for Mega 2560 (0-53 are digital/PWM, A0-A15 are 54-69)
    if (pin < 0 || pin > 69)
    {
        out.print(F("Err: Invalid pin "));
        out.println(pin);
        return;
    }

    if (strcmp(op, "read") == 0)
    {

        out.print(F("Pin "));
        out.print(pin);
        out.print(F(" state: "));
        out.println(digitalRead(pin));
    }
    else if (strcmp(op, "write") == 0)
    {
        if (!valStr)
        {
            out.println(F("Err: Value required for write."));
            return;
        }
        digitalWrite(pin, atoi(valStr) > 0 ? HIGH : LOW);
        out.println(F("OK"));
    }
    else if (strcmp(op, "toggle") == 0)
    {
        digitalWrite(pin, !digitalRead(pin));
        out.println(F("OK"));
    }
    else
    {
        out.println(F("Err: Invalid operation. Use: read, write, or toggle"));
    }
}

void cmd_pwm(Print &out)
{
    char *pinStr = strtok(NULL, " ");
    char *valStr = strtok(NULL, " ");
    if (!pinStr || !valStr)
    {
        out.println(F("Usage: pwm <pin> <value 0-255>"));
        return;
    }
    analogWrite(atoi(pinStr), atoi(valStr));
    out.println(F("OK"));
}

void cmd_adc(Print &out)
{
    char *pinStr = strtok(NULL, " ");
    if (!pinStr)
    {
        out.println(F("Usage: adc <pin>"));
        return;
    }
    out.println(analogRead(atoi(pinStr)));
}
