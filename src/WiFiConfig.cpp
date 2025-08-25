#include "WiFiConfig.h"

WiFiConfig::WiFiConfig(const char* ssid, const char* password) : _ssid(ssid), _password(password) {}

bool WiFiConfig::connect() {
    WiFi.begin(_ssid, _password);
    Serial.print("Connecting to WiFi");
    int attempts = 0;
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
        attempts++;
        if (attempts > 20) { // 10 seconds timeout
            Serial.println("\nConnection failed!");
            return false;
        }
    }
    Serial.println("\nConnected to WiFi");
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());
    return true;
}

bool WiFiConfig::isConnected() {
    return WiFi.status() == WL_CONNECTED;
}