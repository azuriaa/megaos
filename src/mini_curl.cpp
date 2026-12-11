#include "mini_curl.h"
#include <string.h>

void performCurl(Print& out, const char* method, const char* host, const char* path, const char* body) {
    EthernetClient client;
    if (client.connect(host, 80)) {
        client.print(method); client.print(F(" ")); client.print(path); client.println(F(" HTTP/1.0"));
        client.print(F("Host: ")); client.println(host);
        client.println(F("User-Agent: MegaOS/0.1"));
        if (body) {
            client.println(F("Content-Type: application/json"));
            client.print(F("Content-Length: ")); client.println(strlen(body));
            client.println();
            client.println(body);
        } else {
            client.println();
        }

        unsigned long timeout = millis();
        bool headerParsed = false;
        while (client.connected()) {
            if (client.available()) {
                char c = client.read();
                
                // Deteksi HTTP version (memaksa 1.0)
                if (!headerParsed && c == 'H') {
                    // Cek "HTTP/1.1" atau lebih tinggi
                    // Header biasanya: "HTTP/1.1 200 OK"
                    // Kita lompat ke versi
                    for(int i=0; i<6; i++) client.read(); // Skip "HTTP/1"
                    char ver = client.read();
                    if (ver != '0') {
                        out.println(F("\n[ERR] Server version mismatch (Only HTTP/1.0 supported)"));
                        client.stop();
                        return;
                    }
                    headerParsed = true;
                }
                
                out.write(c);
                timeout = millis();
            }
            if (millis() - timeout > 5000) break;
        }
        client.stop();
    } else {
        out.println(F("[ERR] Connection failed"));
    }
}
