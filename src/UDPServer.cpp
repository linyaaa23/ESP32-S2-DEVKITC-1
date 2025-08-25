#include "UDPServer.h"
#include <Arduino.h>

UDPServer::UDPServer() : _localPort(0) {}

uint8_t UDPServer::begin(uint16_t localPort) {
    _localPort = localPort;
    uint8_t status = _udp.begin(localPort);
    if (status) {
        Serial.printf("UDP server started at port %d\n", _localPort);
    } else {
        Serial.println("Failed to start UDP server");
    }
    return _udp.begin(_localPort) ? 1 : 0;
}

bool UDPServer::sendData(const char* remoteIP, uint16_t remotePort, const char* data) {
    if (_udp.beginPacket(remoteIP, remotePort)) {
        _udp.print(data);  // 使用print而不是println避免额外换行
        return _udp.endPacket();
    }
    return false;
}

String UDPServer::receiveData(){
    String data = "";
    int packetSize = _udp.parsePacket();
    if (packetSize) {
        char buffer[256];  // 假设最大接收数据长度为255字符
        int len = _udp.read(buffer, sizeof(buffer) - 1);
        if (len > 0) {
            buffer[len] = '\0';  // 确保字符串以null结尾
            data = String(buffer);
            data.trim();  // 去除首尾空格和换行符
            Serial.printf("Received UDP data: %s\n", data.c_str());
        }
    }
    return data;
}