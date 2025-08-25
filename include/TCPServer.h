#ifndef _TCP_SERVER_H_
#define _TCP_SERVER_H_

#include <WiFi.h>

class TCPServer {
public:
    TCPServer(const char* host, uint16_t port);

    bool connect();              
    void disconnect();           
    bool sendData(const char* data); 
    bool isConnected();          
    String receiveData();        

    bool begin();                
    WiFiClient accept();         

private:
    WiFiClient _client;
    WiFiServer _server;
    const char* _host;
    uint16_t _port;
};

#endif