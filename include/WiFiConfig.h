#ifndef _WIFI_CONFIG_H_
#define _WIFI_CONFIG_H_

#include <WiFi.h>

class WiFiConfig {
public:
    WiFiConfig(const char* ssid, const char* password);
    bool connect();
    bool isConnected();

private:
    const char* _ssid;
    const char* _password;
};

#endif