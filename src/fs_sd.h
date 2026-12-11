#ifndef FS_SD_H
#define FS_SD_H

#include <Arduino.h>
#include <SPI.h>
#include <SD.h>
#include "config.h"
#include "shell.h" // Tambahkan ini agar executeLine dikenal

extern bool sdMounted;
extern char cwd[32];

bool mountSD();
void umountSD();
void cmd_ls(Print &out);
void cmd_pwd(Print &out);
void cmd_cd(Print &out);
void cmd_cat(Print &out);
void cmd_mkdir(Print &out);
void cmd_rm(Print &out);
void runScriptFile(const char *filename, Print &out);

#endif
