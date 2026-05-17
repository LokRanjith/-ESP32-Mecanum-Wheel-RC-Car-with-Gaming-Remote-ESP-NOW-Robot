#include <esp_now.h>
#include <WiFi.h>

#define LX_PIN 34
#define LY_PIN 35

#define RX_PIN 32
#define RY_PIN 33

#define BTN_PIN 25

typedef struct {
  int LX;
  int LY;
  int RX;
  int RY;
  bool button;
} Data;

Data data;

uint8_t receiverMAC[] = {0x28, 0x05, 0xA5, 0x30, 0x52, 0xB0};

void onDataSent(const wifi_tx_info_t *info, esp_now_send_status_t status) {
  Serial.print("📡 Send Status: ");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "SUCCESS ✅" : "FAILED ❌");
}

void setup() {
  Serial.begin(115200);
  pinMode(BTN_PIN, INPUT_PULLUP);

  WiFi.mode(WIFI_STA);

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW Init Failed");
    return;
  }

  esp_now_register_send_cb(onDataSent);

  esp_now_peer_info_t peer = {};
  memcpy(peer.peer_addr, receiverMAC, 6);
  peer.channel = 1;
  peer.encrypt = false;

  esp_now_add_peer(&peer);

  Serial.println("🎮 Transmitter Ready");
}

void loop() {

  data.LX = analogRead(LX_PIN);
  data.LY = analogRead(LY_PIN);
  data.RX = analogRead(RX_PIN);
  data.RY = analogRead(RY_PIN);
  data.button = !digitalRead(BTN_PIN);

  esp_now_send(receiverMAC, (uint8_t *)&data, sizeof(data));

  Serial.print("TX -> ");
  Serial.print("LX:"); Serial.print(data.LX);
  Serial.print(" LY:"); Serial.print(data.LY);
  Serial.print(" RX:"); Serial.print(data.RX);
  Serial.print(" RY:"); Serial.print(data.RY);
  Serial.print(" BTN:"); Serial.println(data.button);

  delay(100);
}