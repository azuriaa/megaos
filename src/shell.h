#ifndef SHELL_H
#define SHELL_H

#include <Arduino.h>
#include <Print.h>
#include "config.h"

void executeLine(char *line, Print &out);
void shellLoop(Print &out, char *buffer, int &pos);
#endif
