#include <Arduino.h>
#include <Ethernet.h>

// MAC address for Ethernet shield
byte mac[] = {0xDE, 0xAD, 0xBE, 0xEF, 0xFE, 0xED};
EthernetServer telnetServer(23);
