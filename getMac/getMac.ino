#include "WiFi.h"

void setup(){
  Serial.begin(115200);
  
  // 将 Wi-Fi 设置为 Station 模式
  WiFi.mode(WIFI_STA);
  
  // 打印主板的 MAC 地址
  Serial.println();
  Serial.print("此 ESP32 主板的 MAC 地址为: ");
  Serial.println(WiFi.macAddress());
}

void loop(){
  // 无需在 loop 中执行任何操作
}