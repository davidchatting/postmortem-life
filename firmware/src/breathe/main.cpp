// postmortem-life, breathing only: one sine wave drives the rib cage servo and
// the LEDs. No WiFi, ESP-NOW, accelerometer or sound.
#include <Arduino.h>
#include <ESP32Servo.h>

// ---- Pins (as on the main board PCB) ---------------------------------------
const int PIN_SERVO = 13;
// GPIO2 is a boot strapping pin: the LED driver must not pull it high at reset.
const int PIN_LED = 2;

// ---- Tuning ----------------------------------------------------------------
const float BREATH_S = 7.0;  // length of one breath

// Keep below about 0.5 until the boost module has been tested for heat and sag.
const float LED_MAX_DUTY = 0.5;
const float LED_GAMMA = 2.2;
// LED brightness (0-1, perceived) at the bottom and top of a breath.
const float LED_LOW = 0.10, LED_HIGH = 0.35;

// Set these to suit your mechanism BEFORE attaching it, to avoid stalling.
const float SERVO_CENTRE = 90.0;
const float SERVO_MIN = 60.0, SERVO_MAX = 120.0;
const float SERVO_SWING = 3.0;  // degrees either side of centre
// ESP32Servo's defaults, as used by the sketch that worked on this servo.
const int SERVO_MIN_US = 544, SERVO_MAX_US = 2400;  // 0 and 180 degrees

// ---- PWM: ESP32Servo allocates both channels, so they can't clash -----------
const int LED_FREQ = 1000, LED_BITS = 12;  // TIP120 is slow, so 1 kHz
Servo servo;
ESP32PWM led;

static void writeLed(float level) {
  level = constrain(level, 0.0f, 1.0f);
  led.writeScaled(pow(level, LED_GAMMA) * LED_MAX_DUTY);
}

// Microseconds rather than whole degrees, so small movements stay smooth.
static void writeServo(float angle) {
  servo.writeMicroseconds(SERVO_MIN_US + (SERVO_MAX_US - SERVO_MIN_US) * angle / 180.0f);
}

void setup() {
  servo.setPeriodHertz(50);
  servo.attach(PIN_SERVO, SERVO_MIN_US, SERVO_MAX_US);
  writeServo(SERVO_CENTRE);
  led.attachPin(PIN_LED, LED_FREQ, LED_BITS);
  writeLed(0);
}

void loop() {
  float wave = sin(TWO_PI * fmod(millis() / 1000.0f, BREATH_S) / BREATH_S);  // -1 to 1
  writeLed(LED_LOW + (LED_HIGH - LED_LOW) * (0.5f + 0.5f * wave));
  writeServo(constrain(SERVO_CENTRE + SERVO_SWING * wave, SERVO_MIN, SERVO_MAX));
  delay(10);
}
