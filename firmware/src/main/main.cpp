// postmortem-life: the creature breathes with its servo and LEDs, and wakes on
// presence.
//
// Dormant: slow, shallow, dim breathing.
// Awake:   a startled flash of light and a sound, then faster, deeper
//          breathing.
//
// One sine wave drives both the rib cage servo and the LEDs, so they move as one
// body.
#include <Arduino.h>
#include <ESP32Servo.h>
#include <WiFi.h>
#include <Wire.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include <string.h>

#include "protocol.h"

// ---- Pins (as on the main board PCB) ---------------------------------------
const int PIN_SDA = 21;
const int PIN_SCL = 22;
const int PIN_SERVO = 13;
// GPIO2 is a boot strapping pin: the LED driver must not pull it high at reset.
const int PIN_LED = 2;
const int PIN_SOUND = 17;  // the sound board's one trigger, plays T00.WAV

// ---- Tuning ----------------------------------------------------------------
// Keep below about 0.5 until the boost module has been tested for heat and sag.
const float LED_MAX_DUTY = 0.5;
const float LED_GAMMA = 2.2;
// LED brightness range (0-1, perceived) at the bottom and top of a breath.
const float LED_DORMANT_LOW = 0.10, LED_DORMANT_HIGH = 0.35;
const float LED_AWAKE_LOW = 0.35, LED_AWAKE_HIGH = 1.00;

// Set these to suit your mechanism BEFORE attaching it, to avoid stalling.
const float SERVO_CENTRE = 90.0;
const float SERVO_MIN = 60.0, SERVO_MAX = 120.0;
// How far the rib cage moves either side of centre, in degrees.
const float SERVO_DORMANT_SWING = 3.0, SERVO_AWAKE_SWING = 10.0;
// ESP32Servo's defaults, as used by the sketch that worked on this servo.
const int SERVO_MIN_US = 544, SERVO_MAX_US = 2400;  // 0 and 180 degrees

const float BREATH_DORMANT_S = 7.0, BREATH_AWAKE_S = 2.8;
const float WAKE_RISE_S = 1.5, SLEEP_FALL_S = 6.0;
const float STARTLE_DECAY_S = 0.6;

const uint32_t AWAKE_HOLD_MS = 30000;  // stay awake this long after last presence

// Bump size that wakes the creature, in g. Raise it if the creature's own
// breathing wakes it; watch "bump" on the serial monitor to choose a value.
const float ACCEL_WAKE_G = 0.15;
const uint32_t ACCEL_IGNORE_MS = 5000;  // settling time after boot and after sleep

// The wake sound is T00.WAV on the sound board (see README).
const uint32_t SOUND_PULSE_MS = 150;  // the board needs more than about 125 ms

// ---- PWM: ESP32Servo allocates both channels, so they can't clash -----------
const int LED_FREQ = 1000, LED_BITS = 12;  // TIP120 is slow, so 1 kHz
Servo servo;
ESP32PWM led;

// ---- ADXL345 ---------------------------------------------------------------
// 0x53 with SDO low (most GY-291 boards), 0x1D with SDO high.
const uint8_t ADXL_ADDRS[] = {0x53, 0x1D};
uint8_t ADXL_ADDR = 0x53;
const uint8_t REG_DEVID = 0x00, REG_BW_RATE = 0x2C, REG_POWER_CTL = 0x2D;
const uint8_t REG_DATA_FORMAT = 0x31, REG_DATAX0 = 0x32;
const float ADXL_LSB_PER_G = 256.0;  // full resolution mode
bool accelOk = false;

// ---- State -----------------------------------------------------------------
enum State { DORMANT, AWAKE };
State state = DORMANT;
float energy = 0, breathPos = 0, startle = 0;
uint32_t lastPresence = 0, accelIgnoreUntil = 0;
bool soundOn = false;
uint32_t soundEnd = 0;
volatile bool remotePresence = false;

// ---- Outputs ---------------------------------------------------------------
static void writeLed(float level) {
  level = constrain(level, 0.0f, 1.0f);
  led.writeScaled(pow(level, LED_GAMMA) * LED_MAX_DUTY);
}

// Microseconds rather than whole degrees, so small movements stay smooth.
static void writeServo(float angle) {
  servo.writeMicroseconds(SERVO_MIN_US + (SERVO_MAX_US - SERVO_MIN_US) * angle / 180.0f);
}

// The trigger pin is pulled low to fire and otherwise left floating.
static void playSound() {
  if (soundOn) return;
  digitalWrite(PIN_SOUND, LOW);
  soundOn = true;
  soundEnd = millis() + SOUND_PULSE_MS;
}

static void updateSound(uint32_t now) {
  if (soundOn && (int32_t)(now - soundEnd) >= 0) {
    digitalWrite(PIN_SOUND, HIGH);
    soundOn = false;
  }
}

// ---- Accelerometer ---------------------------------------------------------
static void adxlWrite(uint8_t reg, uint8_t value) {
  Wire.beginTransmission(ADXL_ADDR);
  Wire.write(reg);
  Wire.write(value);
  Wire.endTransmission();
}

// Lists every device that answers on the I2C bus, to help with wiring.
static void scanI2c() {
  Serial.print("I2C devices:");
  int found = 0;
  for (uint8_t addr = 1; addr < 127; addr++) {
    Wire.beginTransmission(addr);
    if (Wire.endTransmission() == 0) {
      Serial.printf(" 0x%02X", addr);
      found++;
    }
  }
  Serial.println(found ? "" : " none");
}

static bool adxlProbe(uint8_t addr) {
  Wire.beginTransmission(addr);
  Wire.write(REG_DEVID);
  if (Wire.endTransmission(false) != 0) return false;
  return Wire.requestFrom(addr, (uint8_t)1) == 1 && Wire.read() == 0xE5;
}

static bool adxlBegin() {
  bool ok = false;
  for (uint8_t addr : ADXL_ADDRS) {
    if (adxlProbe(addr)) {
      ADXL_ADDR = addr;
      ok = true;
      break;
    }
  }
  if (!ok) return false;
  adxlWrite(REG_BW_RATE, 0x0A);      // 100 Hz
  adxlWrite(REG_DATA_FORMAT, 0x08);  // full resolution, +/-2 g
  adxlWrite(REG_POWER_CTL, 0x08);    // measure
  return true;
}

// Returns how far the latest reading is from its slow average, in g.
static float readBump() {
  static float avg[3];
  static bool primed = false;
  Wire.beginTransmission(ADXL_ADDR);
  Wire.write(REG_DATAX0);
  if (Wire.endTransmission(false) != 0) return 0;
  if (Wire.requestFrom(ADXL_ADDR, (uint8_t)6) != 6) return 0;
  float sum = 0;
  for (int i = 0; i < 3; i++) {
    int low = Wire.read();
    int high = Wire.read();
    float g = (int16_t)(low | (high << 8)) / ADXL_LSB_PER_G;
    if (!primed) avg[i] = g;
    float d = g - avg[i];
    sum += d * d;
    avg[i] += d * 0.02f;
  }
  primed = true;
  return sqrt(sum);
}

// ---- ESP-NOW ---------------------------------------------------------------
static void onReceive(const uint8_t *, const uint8_t *data, int len) {
  if (len != sizeof(PresenceMsg)) return;
  PresenceMsg msg;
  memcpy(&msg, data, sizeof(msg));
  if (msg.magic == PRESENCE_MAGIC && msg.motion) remotePresence = true;
}

static void espNowBegin() {
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  WiFi.setSleep(false);
  esp_wifi_set_promiscuous(true);
  esp_wifi_set_channel(ESPNOW_CHANNEL, WIFI_SECOND_CHAN_NONE);
  esp_wifi_set_promiscuous(false);
  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW init failed: PIR nodes will be ignored");
    return;
  }
  esp_now_register_recv_cb(onReceive);
}

// ---- Behaviour -------------------------------------------------------------
static void presence(uint32_t now, const char *source) {
  lastPresence = now;
  if (state == DORMANT) {
    Serial.printf("waking: %s\n", source);
    state = AWAKE;
    startle = 1;
    playSound();
  }
}

static void goDormant(uint32_t now) {
  Serial.println("going dormant");
  state = DORMANT;
  accelIgnoreUntil = now + ACCEL_IGNORE_MS;
}

static float mix(float a, float b, float t) { return a + (b - a) * t; }

static void animate(float dt) {
  float target = state == AWAKE ? 1 : 0;
  float tau = state == AWAKE ? WAKE_RISE_S : SLEEP_FALL_S;
  energy += (target - energy) * min(1.0f, dt / tau);
  startle *= exp(-dt / STARTLE_DECAY_S);

  breathPos += dt / mix(BREATH_DORMANT_S, BREATH_AWAKE_S, energy);
  if (breathPos >= 1) breathPos -= 1;
  float wave = sin(TWO_PI * breathPos);  // -1 to 1

  float light = max(0.5f + 0.5f * wave, startle);
  writeLed(mix(mix(LED_DORMANT_LOW, LED_AWAKE_LOW, energy), mix(LED_DORMANT_HIGH, LED_AWAKE_HIGH, energy), light));

  // The rib cage follows the pure sine: the startle only shows in the light.
  float swing = mix(SERVO_DORMANT_SWING, SERVO_AWAKE_SWING, energy);
  writeServo(constrain(SERVO_CENTRE + swing * wave, SERVO_MIN, SERVO_MAX));
}

// ---- Arduino ---------------------------------------------------------------
void setup() {
  Serial.begin(115200);

  pinMode(PIN_SOUND, OUTPUT_OPEN_DRAIN);
  digitalWrite(PIN_SOUND, HIGH);
  servo.setPeriodHertz(50);
  servo.attach(PIN_SERVO, SERVO_MIN_US, SERVO_MAX_US);
  writeServo(SERVO_CENTRE);
  led.attachPin(PIN_LED, LED_FREQ, LED_BITS);
  writeLed(0);

  Wire.begin(PIN_SDA, PIN_SCL);
  Wire.setTimeOut(20);
  scanI2c();
  accelOk = adxlBegin();
  if (accelOk) {
    Serial.printf("ADXL345 found at 0x%02X\n", ADXL_ADDR);
  } else {
    Serial.println("ADXL345 not found: touch wake disabled (check SDA D21, SCL D22, power)");
  }

  espNowBegin();
  accelIgnoreUntil = millis() + ACCEL_IGNORE_MS;
  Serial.println("creature running");
}

void loop() {
  static uint32_t last = millis();
  uint32_t now = millis();
  if (now - last < 10) return;
  float dt = (now - last) / 1000.0f;
  last = now;

  if (remotePresence) {
    remotePresence = false;
    presence(now, "PIR");
  }

  // Only dormant: when awake its own bigger movements would keep it awake.
  float bump = accelOk ? readBump() : 0;
  if (state == DORMANT && (int32_t)(now - accelIgnoreUntil) >= 0 && bump > ACCEL_WAKE_G) {
    Serial.printf("bump %.2f g\n", bump);
    presence(now, "accelerometer");
  }

  if (state == AWAKE && now - lastPresence > AWAKE_HOLD_MS) goDormant(now);

  updateSound(now);
  animate(dt);
}
