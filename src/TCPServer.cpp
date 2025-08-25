 #include "TCPServer.h"

TCPServer::TCPServer(const char* host, uint16_t port)
    : _host(host), _port(port), _server(port) {}

bool TCPServer::connect() {
    // 只有当host非空时才尝试连接（客户端模式）
    if (_host && strlen(_host) > 0) {
        if (!_client.connect(_host, _port)) {
            Serial.println("Connection to TCP server failed!");
            return false;
        }
        Serial.println("Connected to TCP server!");
        return true;
    }
    return false;
}

void TCPServer::disconnect() {
    if (_client.connected()) {
        _client.stop();
    }
}
//自动重连机制
bool TCPServer::sendData(const char* data) {
    if (!_client.connected()) {
        if (!connect()) {
            return false;
        }
    }
    _client.println(data);
    return true;
}

bool TCPServer::isConnected() {
    return _client.connected();
}

String TCPServer::receiveData() {
    String data = "";
    if (_client.connected() && _client.available()) {
        data = _client.readStringUntil('\n');
        data.trim();//清除首尾空白符
    }
    return data;
}

bool TCPServer::begin() {
    _server.begin();
    Serial.printf("TCP Server listening on port %d\n", _port);
    return true;
}

WiFiClient TCPServer::accept() {
    return _server.available();
}