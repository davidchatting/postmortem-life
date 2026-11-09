// ESP-NOW message sent from the PIR sensor nodes to the main board.
#pragma once
#include <stdint.h>

// Every board must use the same channel.
const uint8_t ESPNOW_CHANNEL = 1;
const uint32_t PRESENCE_MAGIC = 0x43524541;  // "CREA"

struct __attribute__((packed)) PresenceMsg {
  uint32_t magic;
  uint8_t motion;
};
