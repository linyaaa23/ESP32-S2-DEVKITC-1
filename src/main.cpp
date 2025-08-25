#include <Arduino.h>
#include "WiFiConfig.h"
#include "TCPServer.h"
#include "UDPServer.h"
#include "IOTPlatform.h"

const char* ssid = "OPPO Find X5 Pro";
const char* password = "lql200525";
const uint8_t servoPin = 14; // 舵机控制引脚
const char* tcpHost =  nullptr; // 
const uint16_t tcpPort = 4242; //  

const char* udpHost = "192.168.145.109"; // 
 
const uint16_t udpLocalPort = 5001;
const uint16_t udpRemoteport = 5002; //
const uint8_t neoPixelPin = 18; // 使用 GPIO18 控制 NeoPixel

IOTPlatform iotplatform(ssid, password,
                        tcpHost, tcpPort,
                        udpLocalPort, udpHost,udpRemoteport,neoPixelPin);

void setup() {
    Serial.begin(115200);
    delay(1000);
    iotplatform.setup();
     
    
    // 添加额外硬件测试
    pinMode(18, OUTPUT);
    digitalWrite(18, HIGH); // 初始点亮LED
    
    Serial.println("初始测试: LED点亮2秒");
    delay(2000);
    digitalWrite(18, LOW);
}


void loop() {
    iotplatform.loop();//处理网络命令、LED状态和心跳
    

}