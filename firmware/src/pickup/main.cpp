// postmortem-life, pick-up test: everything stays off until the ADXL345 feels
// the device move, then the sound trigger is held for 1 s and the LEDs come on
// for 1 s. No servo, WiFi or ESP-NOW.
#include <Arduino.h>
#include <Wire.h>

// ---- Pins (as on the main board PCB) ---------------------------------------
const int PIN_SDA = 21;
const int PIN_SCL = 22;
// GPIO2 is a boot strapping pin: the LED driver must not pull it high at reset.
const int PIN_LED = 2;
const int PIN_SOUND = 17;  // sound board trigger, plays T00.WAV

// ---- Tuning ----------------------------------------------------------------
// Movement that counts as picked up, in g. Watch "move" on the serial monitor
// to choose a value: lower is more sensitive.
const float PICKUP_G = 0.15;
const uint32_t ON_MS = 1000;      // how long the sound trigger and LEDs stay on
const uint32_t SETTLE_MS = 2000;  // ignore movement after boot and after a trigger

// Keep below about 0.5 until the boost module has been tested for heat and sag.
const float LED_MAX_DUTY = 0.5;
const int LED_CHANNEL = 0, LED_FREQ = 1000, LED_BITS = 12;  // TIP120 is slow, so 1 kHz

// ---- ADXL345 ---------------------------------------------------------------
// 0x53 with SDO low (most GY-291 boards), 0x1D with SDO high.
const uint8_t ADXL_ADDRS[] = {0x53, 0x1D};
uint8_t ADXL_ADDR = 0x53;
const uint8_t REG_DEVID = 0x00, REG_BW_RATE = 0x2C, REG_POWER_CTL = 0x2D;
const uint8_t REG_DATA_FORMAT = 0x31, REG_DATAX0 = 0x32;
const float ADXL_LSB_PER_G = 256.0;  // full resolution mode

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
  Serial.printf("ADXL345 at 0x%02X\n", ADXL_ADDR);
  adxlWrite(REG_BW_RATE, 0x0A);      // 100 Hz
  adxlWrite(REG_DATA_FORMAT, 0x08);  // full resolution, +/-2 g
  adxlWrite(REG_POWER_CTL, 0x08);    // measure
  return true;
}

// How far the latest reading is from its slow average, in g.
static float avg[3];
static bool primed = false;

static float readMove() {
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

// ---- Outputs ---------------------------------------------------------------
static void setOn(bool on) {
  ledcWrite(LED_CHANNEL, on ? (uint32_t)(LED_MAX_DUTY * ((1 << LED_BITS) - 1)) : 0);
  digitalWrite(PIN_SOUND, on ? LOW : HIGH);  // trigger pulled low to play
}

// ---- Arduino ---------------------------------------------------------------
bool accelOk = false;
uint32_t ignoreUntil = 0;

void setup() {
  Serial.begin(115200);
  pinMode(PIN_SOUND, OUTPUT_OPEN_DRAIN);
  ledcSetup(LED_CHANNEL, LED_FREQ, LED_BITS);
  ledcAttachPin(PIN_LED, LED_CHANNEL);
  setOn(false);

  Wire.begin(PIN_SDA, PIN_SCL);
  Wire.setTimeOut(20);
  scanI2c();
  accelOk = adxlBegin();
  Serial.println(accelOk ? "ADXL345 found, waiting to be picked up"
                         : "ADXL345 not found: check SDA D21, SCL D22 and power, then reset");
  ignoreUntil = millis() + SETTLE_MS;
}

void loop() {
  if (!accelOk) {
    delay(1000);
    return;
  }
  float move = readMove();
  uint32_t now = millis();
  if ((int32_t)(now - ignoreUntil) >= 0 && move > PICKUP_G) {
    Serial.printf("picked up: move %.2f g\n", move);
    setOn(true);
    delay(ON_MS);
    setOn(false);
    primed = false;  // take the new resting position as the baseline
    ignoreUntil = millis() + SETTLE_MS;
  }
  delay(10);
}
