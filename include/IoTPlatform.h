#ifndef _IOT_PLATFORM_H_
#define _IOT_PLATFORM_H_

#include "WiFiConfig.h"
#include "TCPServer.h"
#include "UDPServer.h"
#include <Adafruit_NeoPixel.h>

class IOTPlatform {
public:
    IOTPlatform(const char* ssid, const char* password, 
               const char* tcpHost, uint16_t tcpPort,
               uint16_t udpLocalPort, const char* udpRemoteHost, uint16_t udpRemotePort,
               uint8_t neoPixelPin);
    
    void setup();
    void loop();
    void setLEDColor(uint8_t r, uint8_t g, uint8_t b);
    


private:
    void handleCommand(const String& command, WiFiClient& client);
    void sendHeartbeat();
    void processNetworkCommands();
    bool _isInitialized = false;
    
    WiFiConfig _wifiConfig;
    TCPServer _tcpServer;
    UDPServer _udpServer;
    Adafruit_NeoPixel _led;
    WiFiClient _persistentClient;
   
    const char* _udpRemoteHost;
    uint16_t _udpRemotePort;
    uint16_t _udpLocalPort;
    unsigned long _lastHeartbeatTime;
    static const unsigned long HEARTBEAT_INTERVAL = 5000;
    bool _isUserControlMode = false; // 是否处于用户控制模式
    uint32_t _lastUserCommandTime = 0; // 上次用户命令时间戳
};

#endif