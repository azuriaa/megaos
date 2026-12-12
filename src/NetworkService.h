#ifndef NETWORK_SERVICE_H
#define NETWORK_SERVICE_H

#include <Ethernet.h>

class NetworkService {
private:
    byte* _mac;

public:
    NetworkService(byte* mac) : _mac(mac) {}

    void begin() {
        Ethernet.begin(_mac);
    }

    IPAddress getLocalIP() {
        return Ethernet.localIP();
    }
};

#endif
