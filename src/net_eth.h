#ifndef NET_ETH_H
#define NET_ETH_H

#include <Arduino.h>
#include <Ethernet.h>

void cmd_ifconfig(Print &out);
void cmd_tcpcheck(Print &out);
void cmd_ping(Print &out);
void cmd_curl(Print &out);

#endif
