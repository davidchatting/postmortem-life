// postmortem-life: the wearable breathes, and how fast it breathes depends on
// how active it is.
//
// Activity runs from 0 (at rest) to 1 (fully active).
//   Inputs:  a person near a PIR node raises it a little (up to a cap); being
//            picked up raises it more, above that cap, and makes it breathe
//            at once. It fades away on its own over time.
//   Breath:  activity sets the time between breaths. At the end of each period
//            the wearable breathes:
//              light  fades in and out, dim at rest, brighter when active;
//              servo  reaches the top of its swing (only above a minimum
//                     activity; otherwise it is detached and still);
//              sound  plays the sample, cut short if the next breath comes first.
//
// Every number you might want to change is in the Tuning section below. Each
// step of loop() is one function call, so any input or output can be switched
// off by commenting out its line.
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
const int PIN_SOUND = 17;  // the sound board's one trigger, plays T00HOLDL.WAV

// ---- Tuning ----------------------------------------------------------------
// Activity (0 = rest, 1 = fully active)
const float ACT_PRESENCE = 0.05;    // added per PIR message (nodes repeat every 2 s while they see motion)
const float ACT_PRESENCE_MAX = 0.5; // presence alone never takes activity above this
const float ACT_PICKUP = 0.40;      // added each time it is picked up...
const float ACT_PICKUP_MIN = 0.8;   // ...and it always reaches at least this
// Picking it up also makes it breathe straight away (light, sound, servo), so
// there is a reaction even when it is already fully active.
const float ACT_HALF_LIFE_S = 60;   // activity halves every this many seconds

// Breathing: seconds between breaths, at rest and fully active
const float BREATH_REST_S = 12.0;
const float BREATH_ACTIVE_S = 3.0;

// Light: perceived brightness (0-1) of the breath, at rest and fully active
const float LIGHT_REST = 0.10;
const float LIGHT_ACTIVE = 1.00;
const float LIGHT_FADE_IN_S = 0.2;   // ramps up after the breath...
const float LIGHT_FADE_OUT_S = 0.5;  // ...and back down after it
const float LIGHT_DELAY_S = 0.1;     // delay before light starts fading in after sound begins
// Keep below about 0.5 until the boost module has been tested for heat and sag.
const float LED_MAX_DUTY = 0.5;
const float LED_GAMMA = 2.2;

// Servo: set these to suit the mechanism BEFORE attaching it, to avoid stalling.
const float SERVO_ACT_MIN = 0.20;    // below this activity the servo detaches
const float SERVO_CENTRE = 85.0;
const float SERVO_MIN = 75.0, SERVO_MAX = 120.0;  // hard limits: never driven outside these
// Degrees either side of centre: swings up from the peak on each breath.
const float SERVO_REST_SWING = 10, SERVO_ACTIVE_SWING = 30.0;
const float SERVO_MOVE_TIME_S = 0.3;  // time to swing or return to centre
const int SERVO_MIN_US = 544, SERVO_MAX_US = 2400;  // ESP32Servo's 0 and 180 degrees

// Sound: the trigger is held low for the length of the sample, or until just
// before the next breath on shorter breaths (needs T00HOLDL.WAV, see README)
const float SOUND_ACT_MIN = 0.0;     // no sound on breaths below this activity
const uint32_t SOUND_MS = 3000;      // the sample is three seconds long
const uint32_t SOUND_GAP_MS = 100;   // released this long before the next breath, so it retriggers
const float SERVO_START_DELAY_S = 0.0;    // when to start servo after sound starts
const float LIGHT_START_DELAY_S = 2.5;    // when to start light after sound starts (near end of sound)

// Pickup: how big a bump counts, in g. Raise it if the wearable's own servo
// sets it off; watch "pickup" on the serial monitor to choose a value.
const float PICKUP_G = 0.15;
const uint32_t PICKUP_COOLDOWN_MS = 3000;  // one pickup counts once

const uint32_t REPORT_MS = 1000;     // serial status line; 0 to turn off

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
uint32_t now = 0;        // millis() at this step
float dt = 0;            // seconds since the last step
float activity = 0;      // 0 to 1
float breathPhase = 0;   // 0 to 1 through the current period; a breath at 0
bool breathNow = false;  // true for the one step on which a breath happens
volatile bool remotePresence = false;

// ---- Helpers ---------------------------------------------------------------
static float mix(float a, float b, float t) { return a + (b - a) * t; }

static void logActivity(const char *source) { Serial.printf("%s: activity %.2f\n", source, activity); }

static float breathPeriodS() { return mix(BREATH_REST_S, BREATH_ACTIVE_S, activity); }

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

// ---- Inputs ----------------------------------------------------------------
// A person near either PIR node.
static void readPresence() {
  if (!remotePresence) return;
  remotePresence = false;
  if (activity < ACT_PRESENCE_MAX) activity = min(activity + ACT_PRESENCE, ACT_PRESENCE_MAX);
  logActivity("presence");
}

// Being picked up (or knocked) shows as a bump on the accelerometer.
static void readPickup() {
  static uint32_t ignoreUntil = PICKUP_COOLDOWN_MS;  // let it settle after boot
  if (!accelOk) return;
  float bump = readBump();
  if ((int32_t)(now - ignoreUntil) < 0 || bump < PICKUP_G) return;
  ignoreUntil = now + PICKUP_COOLDOWN_MS;
  Serial.printf("bump %.2f g\n", bump);
  activity = constrain(max(activity + ACT_PICKUP, ACT_PICKUP_MIN), 0.0f, 1.0f);
  logActivity("pickup");
  // Bring the next breath forward to just after the sound's release gap, so the
  // trigger is released and pressed again for a fresh sample.
  float leadS = 2.0f * SOUND_GAP_MS / 1000;
  breathPhase = max(breathPhase, 1 - leadS / breathPeriodS());
}

// ---- Behaviour -------------------------------------------------------------
static void fadeActivity() { activity *= exp2(-dt / ACT_HALF_LIFE_S); }

// Moves through the period between breaths. The phase advances at a rate set by
// the current activity, so a sudden pickup shortens the breath already under way.
static void breathe() {
  breathPhase += dt / breathPeriodS();
  breathNow = breathPhase >= 1;
  if (breathNow) breathPhase -= 1;
}

// ---- Outputs ---------------------------------------------------------------
static void writeLed(float level) {
  level = constrain(level, 0.0f, 1.0f);
  led.writeScaled(pow(level, LED_GAMMA) * LED_MAX_DUTY);
}

// A pulse that starts after the servo finishes moving.
// Timing: starts after LIGHT_START_DELAY_S and fades in and out.
static void driveLight() {
  static uint32_t soundStartTime = 0;
  const float LIGHT_TOTAL_DURATION_S = 1.0;  // maximum total time light can be on
  
  // Safety: never light while servo is attached
  if (servo.attached()) {
    writeLed(0);
    return;
  }
  
  // Track when sound/breath starts
  if (breathNow) {
    soundStartTime = now;
  }
  
  // Don't light until light start delay has passed
  float elapsedSinceSound = (now - soundStartTime) / 1000.0f;
  if (elapsedSinceSound < LIGHT_START_DELAY_S) {
    writeLed(0);
    return;
  }
  
  // Calculate time since light started
  float timeSinceLightStart = elapsedSinceSound - LIGHT_START_DELAY_S;
  
  // Ensure light always turns off after total duration
  if (timeSinceLightStart > LIGHT_TOTAL_DURATION_S) {
    writeLed(0);
    return;
  }
  
  float fadeIn = LIGHT_FADE_IN_S;
  float fadeOut = LIGHT_FADE_OUT_S;
  
  float pulse = 0;
  if (timeSinceLightStart < fadeIn) {
    // Fade in
    pulse = timeSinceLightStart / fadeIn;
  } else if (timeSinceLightStart < LIGHT_TOTAL_DURATION_S - fadeOut) {
    // Hold at full brightness
    pulse = 1.0f;
  } else {
    // Fade out
    pulse = 1.0f - (timeSinceLightStart - (LIGHT_TOTAL_DURATION_S - fadeOut)) / fadeOut;
  }
  
  pulse = constrain(pulse, 0.0f, 1.0f);
  pulse = 0.5f - 0.5f * cos(PI * pulse);  // ease in and out
  writeLed(pulse * mix(LIGHT_REST, LIGHT_ACTIVE, activity));
}

static void writeServo(float angle) {
  angle = constrain(angle, SERVO_MIN, SERVO_MAX);
  servo.writeMicroseconds(SERVO_MIN_US + (SERVO_MAX_US - SERVO_MIN_US) * angle / 180.0f);
}

// Swings to peak on each breath, then returns to center and detaches.
// Timing: starts after SERVO_START_DELAY_S, moves for SERVO_MOVE_TIME_S each way
static void driveServo() {
  static float targetAngle = SERVO_CENTRE;
  static float currentAngle = SERVO_CENTRE;
  static float moveStartTime = 0;
  static bool swingOut = false;  // true when swinging out, false when returning
  static uint32_t soundStartTime = 0;
  
  if (breathNow) {
    bool wanted = activity >= SERVO_ACT_MIN;
    if (wanted && !servo.attached()) {
      servo.setPeriodHertz(50);
      servo.attach(PIN_SERVO, SERVO_MIN_US, SERVO_MAX_US);
      Serial.println("servo attached");
    }
    if (servo.attached()) {
      // Mark when sound starts (breath happens)
      soundStartTime = now;
      // Start movement to swing up after delay
      float swing = mix(SERVO_REST_SWING, SERVO_ACTIVE_SWING, activity);
      targetAngle = SERVO_CENTRE + swing;
      swingOut = true;
      moveStartTime = now + (uint32_t)(SERVO_START_DELAY_S * 1000);
    }
  }
  
  if (!servo.attached()) return;
  
  // Don't move until servo start delay has passed
  if ((int32_t)(now - moveStartTime) < 0) {
    writeServo(SERVO_CENTRE);
    return;
  }
  
  // Move towards target (either out to peak or back to center)
  float elapsedS = (now - moveStartTime) / 1000.0f;
  if (elapsedS < SERVO_MOVE_TIME_S) {
    float progress = elapsedS / SERVO_MOVE_TIME_S;
    if (swingOut) {
      // Swing out to peak
      currentAngle = SERVO_CENTRE + (targetAngle - SERVO_CENTRE) * progress;
    } else {
      // Return to center
      currentAngle = targetAngle + (SERVO_CENTRE - targetAngle) * progress;
    }
    writeServo(currentAngle);
  } else {
    // Completed current movement
    if (swingOut) {
      // Just reached peak, now return to center
      currentAngle = targetAngle;
      writeServo(currentAngle);
      swingOut = false;
      moveStartTime = now;  // Reset timer for return movement
    } else {
      // Returned to center, detach
      currentAngle = SERVO_CENTRE;
      writeServo(currentAngle);
      servo.detach();
      Serial.println("servo detached at center");
    }
  }
}

// The trigger pin is pulled low to play and otherwise left floating. It is held
// for the length of the sample, or released just before the next breath if that
// comes sooner, cutting the sample short (this needs the hold-to-play file name,
// T00HOLDL.WAV).
static void driveSound() {
  static bool playing = false;
  static uint32_t startedAt = 0;
  float untilBreathMs = (1 - breathPhase) * breathPeriodS() * 1000;
  if (playing && (now - startedAt >= SOUND_MS || untilBreathMs < SOUND_GAP_MS)) {
    digitalWrite(PIN_SOUND, HIGH);
    playing = false;
  }
  if (breathNow && !playing && activity >= SOUND_ACT_MIN) {
    digitalWrite(PIN_SOUND, LOW);
    playing = true;
    startedAt = now;
  }
}

static void report() {
  static uint32_t last = 0;
  if (REPORT_MS == 0 || now - last < REPORT_MS) return;
  last = now;
  Serial.printf("activity %.2f  breath every %.1f s  servo %s\n", activity, breathPeriodS(),
                servo.attached() ? "on" : "off");
}

// ---- Arduino ---------------------------------------------------------------
void setup() {
  Serial.begin(115200);

  pinMode(PIN_SOUND, OUTPUT_OPEN_DRAIN);
  digitalWrite(PIN_SOUND, HIGH);
  led.attachPin(PIN_LED, LED_FREQ, LED_BITS);
  writeLed(0);
  // The servo stays detached until activity first reaches SERVO_ACT_MIN.

  Wire.begin(PIN_SDA, PIN_SCL);
  Wire.setTimeOut(20);
  scanI2c();
  accelOk = adxlBegin();
  if (accelOk) {
    Serial.printf("ADXL345 found at 0x%02X\n", ADXL_ADDR);
  } else {
    Serial.println("ADXL345 not found: pickup disabled (check SDA D21, SCL D22, power)");
  }

  espNowBegin();
  Serial.println("wearable running");
}

void loop() {
  static uint32_t last = millis();
  now = millis();
  if (now - last < 10) return;  // about 100 steps a second
  dt = (now - last) / 1000.0f;
  last = now;

  // Inputs
  readPresence();
  readPickup();

  // Behaviour
  fadeActivity();
  breathe();

  // Outputs
  driveLight();
  driveServo();
  driveSound();
  report();
}
