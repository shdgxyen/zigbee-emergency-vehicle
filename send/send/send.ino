#include <esp_now.h> 
#include <WiFi.h>


#define zigbee_init              esp_now_init
#define zigbee_send              esp_now_send
#define zigbee_register_send_cb  esp_now_register_send_cb
#define zigbee_add_peer          esp_now_add_peer
#define zigbee_peer_info_t       esp_now_peer_info_t
#define zigbee_send_info_t       esp_now_send_info_t
#define zigbee_send_status_t     esp_now_send_status_t
#define ZIGBEE_SEND_SUCCESS      ESP_NOW_SEND_SUCCESS
#define ZIGBEE_OK                ESP_OK

// 目标 Zigbee 协调器/终端的 MAC 地址
uint8_t targetAddress[] = {0x54, 0x32, 0x04, 0x32, 0xC3, 0x20};

// 定义发送的数据结构 (改为纯文本结构，专门用于发送串口输入的内容)
typedef struct zigbee_message {
  char textData[200]; // 最大支持一次发送将近 200 个字符
} zigbee_message;

zigbee_message myData;
zigbee_peer_info_t peerInfo;

// 数据发送后的底层回调函数
void OnDataSent(const zigbee_send_info_t *info, zigbee_send_status_t status) {
  Serial.print("[Zigbee 底层状态] -> \t");
  Serial.println(status == ZIGBEE_SEND_SUCCESS ? "投递成功" : "投递失败");
}

void setup() {
  Serial.begin(115200);
  
  // 开启射频天线
  WiFi.mode(WIFI_STA);

  // 初始化 Zigbee 协议栈
  if (zigbee_init() != ZIGBEE_OK) {
    Serial.println("Zigbee 模块初始化失败！");
    return;
  }

  // 注册发送回调
  zigbee_register_send_cb(OnDataSent);

  // 配置目标网络节点
  memcpy(peerInfo.peer_addr, targetAddress, 6);
  peerInfo.channel = 0;  
  peerInfo.encrypt = false;

  // 绑定节点
  if (zigbee_add_peer(&peerInfo) != ZIGBEE_OK){
    Serial.println("绑定 Zigbee 目标节点失败！");
    return;
  }
  
  Serial.println("\n==================================");
  Serial.println("Zigbee 终端已就绪。");
  Serial.println("请在串口输入要发送的文本...");
  Serial.println("==================================");
}

void loop() {
  // 检测串口是否有数据输入
  if (Serial.available() > 0) {
    // 读取串口数据，直到遇到换行符
    String inputString = Serial.readStringUntil('\n');
    
    // 清除首尾多余的回车或空格换行符
    inputString.trim(); 

    if (inputString.length() > 0) {
      // 将串口读到的字符串安全地存入要发送的结构体中
      strncpy(myData.textData, inputString.c_str(), sizeof(myData.textData) - 1);
      myData.textData[sizeof(myData.textData) - 1] = '\0'; // 确保字符串正确结尾

      Serial.print("\n[串口读取] 正在通过 Zigbee 发送: ");
      Serial.println(myData.textData);

      // 调用 Zigbee 接口发送数据
      esp_err_t result = zigbee_send(targetAddress, (uint8_t *) &myData, sizeof(myData));

      if (result != ZIGBEE_OK) {
        Serial.println("[错误] Zigbee 传输链路异常");
      }
    }
  }
}