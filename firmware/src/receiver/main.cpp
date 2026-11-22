// Test receiver: lights the onboard LED while either PIR node reports motion.
#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include <string.h>

#include "protocol.h"

// Onboard LED on most ESP32 dev boards.
const int LED_PIN = 2;
// Nodes repeat every 2 s while motion continues, so treat silence for
// longer than this as no motion.
const uint32_t HOLD_MS = 3000;

static volatile uint32_t lastMotion = 0;
static volatile bool fresh = false;
static uint8_t lastSender[6];

// Runs in the WiFi task: just record the message, print from loop().
static void onReceive(const uint8_t *mac, const uint8_t *data, int len) {
  if (len != sizeof(PresenceMsg)) return;
  PresenceMsg msg;
  memcpy(&msg, data, sizeof(msg));
  if (msg.magic != PRESENCE_MAGIC || !msg.motion) return;
  memcpy(lastSender, mac, 6);
  lastMotion = millis();
  fresh = true;
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);

  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  esp_wifi_set_promiscuous(true);
  esp_wifi_set_channel(ESPNOW_CHANNEL, WIFI_SECOND_CHAN_NONE);
  esp_wifi_set_promiscuous(false);

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW init failed, restarting");
    delay(1000);
    ESP.restart();
  }
  esp_now_register_recv_cb(onReceive);

  Serial.printf("Receiver listening on channel %u, MAC %s\n", ESPNOW_CHANNEL,
                WiFi.macAddress().c_str());
}

void loop() {
  if (fresh) {
    fresh = false;
    Serial.printf("motion from %02x:%02x:%02x:%02x:%02x:%02x\n", lastSender[0],
                  lastSender[1], lastSender[2], lastSender[3], lastSender[4],
                  lastSender[5]);
  }
  bool active = lastMotion != 0 && millis() - lastMotion < HOLD_MS;
  digitalWrite(LED_PIN, active);
  delay(20);
}
