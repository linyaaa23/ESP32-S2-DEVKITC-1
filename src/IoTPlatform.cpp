#include "IOTPlatform.h"
#include <ArduinoJson.h>

IOTPlatform::IOTPlatform(const char* ssid, const char* password,
                         const char* tcpHost, uint16_t tcpPort,
                         uint16_t udpLocalPort, const char* udpRemoteHost, uint16_t udpRemotePort,
                         uint8_t neoPixelPin)
    : _wifiConfig(ssid, password),
      _tcpServer(tcpHost, tcpPort),
      _udpServer(),
      _led(1, neoPixelPin, NEO_GRB + NEO_KHZ800),
      _udpRemoteHost(udpRemoteHost),
      _udpRemotePort(udpRemotePort),
      _udpLocalPort(udpLocalPort),//本地udp端口
      _lastHeartbeatTime(0),
      _persistentClient() {}  // 初始化持久化客户端

void IOTPlatform::setup() {
    if (_wifiConfig.connect()) {
        delay(1000);
    }

    delay(500);

    if (_isInitialized) return;

    Serial.begin(115200);
    delay(1000);

    _tcpServer.begin();
    uint8_t udpStatus = _udpServer.begin(_udpLocalPort);

    if (udpStatus == 1) {
        Serial.println("UDP server started successfully");
    } else {
        Serial.println("Failed to start UDP server");
    }

    IPAddress ip = WiFi.localIP();
    char ipStr[16];
    snprintf(ipStr, sizeof(ipStr), "%d.%d.%d.%d", ip[0], ip[1], ip[2], ip[3]);
    Serial.println("=====网络服务=====");
    Serial.print("设备IP地址: ");
    Serial.println(ipStr);
    Serial.printf("TCP Server: %s:%d\n", ipStr, 4242);
    Serial.printf("UDP Server: %s:%d\n", _udpRemoteHost, _udpRemotePort);

    _led.begin();
    setLEDColor(0, 0, 0);
    Serial.println("IOT Platform initialized once");

    _isInitialized = true;
}

void IOTPlatform::loop() {
    static unsigned long lastCheck = 0;
    const unsigned long checkInterval = 2000;
    
    // 非阻塞式网络检查
    if (millis() - lastCheck > checkInterval) {
        lastCheck = millis();
        
        if (!_wifiConfig.isConnected()) {
            Serial.println("WiFi disconnected. Attempting reconnect...");
            if (!_wifiConfig.connect()) {
                Serial.println("Reconnect failed. Will retry.");
            }
        }
    
    // 检查用户控制模式超时（5分钟无操作则恢复心跳）
    if (_isUserControlMode && (millis() - _lastUserCommandTime > 300000)) {
        _isUserControlMode = false;
        Serial.println("切换回心跳指示灯模式");
    }
    
    // 系统指示灯状态（心跳或用户模式）
    static unsigned long lastIndicatorUpdate = 0;
    if (millis() - lastIndicatorUpdate > 1000) {
        lastIndicatorUpdate = millis();
        
        if (_isUserControlMode) {
            // 用户模式：常亮（不做任何操作）
        } else {
            // 心跳模式：低亮度红灯闪烁
            static bool ledState = false;
            ledState = !ledState;
            uint8_t brightness = ledState ? 10 : 0;
            _led.setPixelColor(0, _led.Color(brightness, 0, 0));
            _led.show();
            Serial.printf("系统指示灯: R:%d\n", brightness);
        }
    }
}
    
    
    // 处理网络命令（必须优先于其他操作）
    processNetworkCommands();
    
    // 发送心跳（每10秒一次）
    static unsigned long lastHeartbeat = 0;
    if (millis() - lastHeartbeat > 10000) {
        lastHeartbeat = millis();
        sendHeartbeat();
        Serial.println("Heartbeat sent");
    }
    
    // LED简单闪烁（验证功能正常）
    static unsigned long lastLedToggle = 0;
    static bool ledState = false;
    if (millis() - lastLedToggle > 1000) {
        lastLedToggle = millis();
        ledState = !ledState;
        setLEDColor(ledState ? 10 : 0, 0, 0); // 低亮度红灯闪烁
    }
}

void IOTPlatform::setLEDColor(uint8_t r, uint8_t g, uint8_t b) {
    _led.setPixelColor(0, _led.Color(r, g, b));
    _led.show();
    Serial.printf("LED set to R:%d G:%d B:%d\n", r, g, b);
     
    // 只有用户控制模式下才更新LED
    if (_isUserControlMode) {
        _led.setPixelColor(0, _led.Color(r, g, b));
        _led.show();
        Serial.printf("用户命令-LED设置: R:%d G:%d B:%d\n", r, g, b);
    }
}

void IOTPlatform::processNetworkCommands() {
    // 检查并接受新客户端连接
    if (!_persistentClient || !_persistentClient.connected()) {
        _persistentClient = _tcpServer.accept();
        if (_persistentClient && _persistentClient.connected()) {
            Serial.println("New TCP client connected");
        }
    }

    // 处理TCP命令
    if (_persistentClient && _persistentClient.connected()) {
        if (_persistentClient.available()) {
            String tcpCommand = _persistentClient.readStringUntil('\n');
            tcpCommand.trim();
            if (tcpCommand.length() > 0 && !tcpCommand.startsWith("{\"type\":\"heartbeat\"}")) {
                Serial.println("TCP Command: " + tcpCommand);
                handleCommand(tcpCommand, _persistentClient);
            }
        }
    }

    // 处理UDP命令
    String udpCommand = _udpServer.receiveData();
    if (udpCommand.length() > 0) {
        Serial.println("UDP Command: " + udpCommand);
        handleCommand(udpCommand, _persistentClient);
    }
}

void IOTPlatform::sendHeartbeat() {
    char heartbeat[128];
    snprintf(heartbeat, sizeof(heartbeat),
             "{\"type\":\"heartbeat\",\"source\":\"%s\",\"ip\":\"%s\"}",
             "esp32", WiFi.localIP().toString().c_str());
    
    // UDP发送
    if (_udpRemoteHost) {
        _udpServer.sendData(_udpRemoteHost, _udpRemotePort, heartbeat);
    }
    
    // TCP发送到持久连接
    if (_persistentClient && _persistentClient.connected()) {
        _persistentClient.println(heartbeat);
    }
    
    Serial.println("[系统] 心跳包已发送");
}

void IOTPlatform::handleCommand(const String& command, WiFiClient& client) {
    StaticJsonDocument<200> doc;
    DeserializationError error = deserializeJson(doc, command);

    if (error) {
        Serial.print("JSON parse error: ");
        Serial.println(error.c_str());
        if (client.connected()) {
            client.println("{\"status\":\"error\",\"message\":\"Invalid JSON format\"}");
        }
        return;
    }

    const char* cmdType = doc["command"];
    if (cmdType == nullptr) {
        Serial.println("Missing 'command' field in request");
        if (client.connected()) {
            client.println("{\"status\":\"error\",\"message\":\"Missing 'command' field\"}");
        }
        return;
    }

    if (strcmp(cmdType, "set_led") == 0) {
        uint8_t r = doc["color"]["r"] | 0;
        uint8_t g = doc["color"]["g"] | 0;
        uint8_t b = doc["color"]["b"] | 0;

        setLEDColor(r, g, b);

        char response[128];
        snprintf(response, sizeof(response),
                 "{\"status\":\"success\",\"command\":\"set_led\",\"color\":{\"r\":%d,\"g\":%d,\"b\":%d}}",
                 r, g, b);
        
        if (client.connected()) {
            client.println(response);
        }
        return;
    }

    Serial.printf("Unknown command: %s\n", cmdType);
    if (client.connected()) {
        client.println("{\"status\":\"error\",\"message\":\"Unknown command (use 'set_led')\"}");
    }
      _isUserControlMode = true;
    _lastUserCommandTime = millis();
}
