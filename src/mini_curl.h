#ifndef MINI_CURL_H
#define MINI_CURL_H

#include <Ethernet.h>
#include <Print.h>

void performCurl(Print& out, const char* method, const char* host, const char* path, const char* body);

#endif
