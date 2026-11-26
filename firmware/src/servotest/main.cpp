// Temporary servo pin test for the main board. Repeats three phases:
//   HIGH   GPIO13 held at 3.3 V (meter should read ~3.3 V)
//   LOW    GPIO13 held at 0 V
//   SWEEP  50 Hz servo pulses sweeping 60-120 degrees (meter ~0.2-0.3 V)
// Each phase is printed on serial with the level the chip reads back on the pin.
#include <Arduino.h>
#include <driver/gpio.h>

const int PIN_SERVO = 13;
const uint32_t PHASE_MS = 8000;
const int SERVO_CHANNEL = 2, SERVO_FREQ = 50, SERVO_BITS = 16;

static void writeServo(float angle) {
  float us = 1000 + 1000 * angle / 180.0f;
  ledcWrite(SERVO_CHANNEL, (uint32_t)(us / 20000.0f * ((1 << SERVO_BITS) - 1)));
}

// Output with the input buffer still on, so the pin can be read back.
static void driveStatic(int level) {
  ledcDetachPin(PIN_SERVO);
  gpio_set_direction((gpio_num_t)PIN_SERVO, GPIO_MODE_INPUT_OUTPUT);
  digitalWrite(PIN_SERVO, level);
}

static void reportStatic(const char *name, int wanted) {
  delay(50);
  int got = gpio_get_level((gpio_num_t)PIN_SERVO);
  Serial.printf("%s: driving %d, pin reads %d%s\n", name, wanted, got,
                got == wanted ? "" : "  <-- MISMATCH: something is holding the pin");
}

void setup() {
  Serial.begin(115200);
  ledcSetup(SERVO_CHANNEL, SERVO_FREQ, SERVO_BITS);
  Serial.println("servo pin test on GPIO13");
}

void loop() {
  driveStatic(HIGH);
  reportStatic("HIGH ", HIGH);
  delay(PHASE_MS);

  driveStatic(LOW);
  reportStatic("LOW  ", LOW);
  delay(PHASE_MS);

  Serial.println("SWEEP: 50 Hz pulses, 60-120 degrees");
  ledcAttachPin(PIN_SERVO, SERVO_CHANNEL);
  gpio_set_direction((gpio_num_t)PIN_SERVO, GPIO_MODE_INPUT_OUTPUT);  // keep read-back
  uint32_t start = millis();
  int highs = 0, samples = 0;
  while (millis() - start < PHASE_MS) {
    float t = (millis() - start) / 2000.0f;
    writeServo(90 + 30 * sin(TWO_PI * t / 2));  // one full sweep every 4 s
    for (int i = 0; i < 20; i++, samples++) {
      highs += gpio_get_level((gpio_num_t)PIN_SERVO);
      delayMicroseconds(500);
    }
  }
  // Pulses are 1.3-1.7 ms of every 20 ms, so expect roughly 6-9% high.
  Serial.printf("SWEEP: pin read high %.1f%% of the time (expect ~6-9%%)\n",
                100.0f * highs / samples);
}
