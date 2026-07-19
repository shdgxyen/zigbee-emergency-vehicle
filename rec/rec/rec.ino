#include <esp_now.h>
#include <WiFi.h>

typedef struct struct_message {
    char a[32];
    int b;
    float c;
    bool d;
} struct_message;

struct_message myData;
void OnDataRecv(const esp_now_recv_info_t *info, const uint8_t *incomingData, int len) {
  memcpy(&myData, incomingData, sizeof(myData));
  
  Serial.print("接收到字节数: ");
  Serial.println(len);
  Serial.print("字符串 (Char): ");
  Serial.println(myData.a);
  Serial.print("整数 (Int): ");
  Serial.println(myData.b);
  Serial.print("浮点数 (Float): ");
  Serial.println(myData.c);
  Serial.print("布尔值 (Bool): ");
  Serial.println(myData.d);
  Serial.println("--------------------");
}

void setup() {
  Serial.begin(115200);
  
  // 将 Wi-Fi 设置为 Station 模式
  WiFi.mode(WIFI_STA);

  // 初始化 zigbee
  if (esp_now_init() != ESP_OK) {
    Serial.println("Zigbee 初始化失败");
    return;
  }

  // 注册接收回调函数
  esp_now_register_recv_cb(OnDataRecv);
}

void loop() {
  // 接收端的数据处理均在回调函数 OnDataRecv 中完成
  // loop 函数无需添加代码，保持空跑即可
}