// PIR sensor node: broadcasts motion to the creature over ESP-NOW.
#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include <string.h>

#include "protocol.h"

const int PIR_PIN = 27;
// PIRs give false readings for a while after power-up.
const uint32_t WARMUP_MS = 60000;
// How often to repeat the message while motion continues.
const uint32_t REPEAT_MS = 2000;

const uint8_t BROADCAST[6] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};

static void sendMotion() {
  PresenceMsg msg = {PRESENCE_MAGIC, 1};
  esp_err_t err = esp_now_send(BROADCAST, (const uint8_t *)&msg, sizeof(msg));
  Serial.println(err == ESP_OK ? "motion sent" : "send failed");
}

void setup() {
  Serial.begin(115200);
  pinMode(PIR_PIN, INPUT_PULLDOWN);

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
  esp_now_peer_info_t peer;
  memset(&peer, 0, sizeof(peer));
  memcpy(peer.peer_addr, BROADCAST, 6);
  peer.channel = ESPNOW_CHANNEL;
  peer.encrypt = false;
  esp_now_add_peer(&peer);

  Serial.println("PIR node warming up");
}

void loop() {
  static bool wasHigh = false;
  static uint32_t lastSend = 0;
  uint32_t now = millis();

  if (now < WARMUP_MS) {
    delay(20);
    return;
  }

  bool high = digitalRead(PIR_PIN) == HIGH;
  if (high && (!wasHigh || now - lastSend >= REPEAT_MS)) {
    sendMotion();
    lastSend = now;
  }
  wasHigh = high;
  delay(20);
}
