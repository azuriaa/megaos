#ifndef FS_SD_H
#define FS_SD_H

#include <Arduino.h>
#include <SPI.h>
#include <SD.h>
#include "config.h"
extern bool sdMounted;
extern char cwd[32];
bool mountSD();
void umountSD();
void runScriptFile(const char *filename, Print &out);

#endif
