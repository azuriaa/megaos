#ifndef HW_IO_H
#define HW_IO_H

#include <Arduino.h>

void cmd_pinmode(Print &out);
void cmd_gpio(Print &out);
void cmd_pwm(Print &out);
void cmd_adc(Print &out);

#endif
