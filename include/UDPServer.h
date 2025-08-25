#ifndef _UDP_SERVER_H_
#define _UDP_SERVER_H_

#include <WiFi.h>
#include <WiFiUdp.h>

class UDPServer {
public:
    UDPServer();
    uint8_t begin(uint16_t localPort);
    bool sendData(const char* remoteIP, uint16_t remotePort, const char* data);
    String receiveData();// Add a method to receive data
private:
    WiFiUDP _udp;
    uint16_t _localPort;
};

#endif