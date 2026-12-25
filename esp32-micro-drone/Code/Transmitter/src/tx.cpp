#include <Arduino.h>
#include <math.h>
#include "EspNowRcLink/Transmitter.h"

// Analog joystick pins (stick 1 = left, stick 2 = right)
const int JOY1_X_PIN = 33; // throttle (left stick up/down)
const int JOY1_Y_PIN = 32; // yaw    (left stick left/right) 
const int JOY2_X_PIN = 35; // roll   (right stick left/right)
const int JOY2_Y_PIN = 34; // pitch  (right stick up/down)
const int SWITCH_PIN = 26; // toggle switch -> channel 5
const int SWITCH2_PIN = 25; // second toggle switch -> channel 6
const int POT1_PIN = 36; // channel 7
const int POT2_PIN = 39; // channel 8

// ADC and RC signal ranges
const int ANALOG_MIN = 0;
const int ANALOG_MAX = 4095;
const int RC_MIN = 1000;
const int RC_MAX = 2000;
const int RC_CENTER = 1500;
const int RC_HALF_SPAN = (RC_MAX - RC_MIN) / 2; // 500 us

// Tuning parameters
const uint32_t SEND_INTERVAL_MS = 20;      // 50 Hz update for smoother feel
const float FILTER_ALPHA = 0.15f;          // 0 < alpha <= 1, lower = smoother 25 tha
const float DEADZONE_FRACTION = 0.05f;     // ±5% stick deadzone around center
const int SWITCH_DEBOUNCE_MS = 120;

class EmaFilter {
public:
  explicit EmaFilter(float a = FILTER_ALPHA) : alpha(a), initialized(false), value(0.0f) {}
  float update(float sample) {
    if (!initialized) {
      value = sample;
      initialized = true;
    } else {
      value = alpha * sample + (1.0f - alpha) * value;
    }
    return value;
  }
private:
  float alpha;
  bool initialized;
  float value;
};

EspNowRcLink::Transmitter tx;

struct StickCenters {
  float yaw;
  float roll;
  float pitch;
};

struct StickTrims {
  int yaw;
  int roll;
  int pitch;
};

static StickCenters centers = {
  ANALOG_MIN + ((ANALOG_MAX - ANALOG_MIN) * 0.5f),
  ANALOG_MIN + ((ANALOG_MAX - ANALOG_MIN) * 0.5f),
  ANALOG_MIN + ((ANALOG_MAX - ANALOG_MIN) * 0.5f)
};

static StickTrims trims = {
  0,   // yaw trim (µs)
  0,   // roll trim (µs)
  0,    // pitch trim (µs)
};

static float measureStickCenter(int pin, size_t samples = 32) {
  uint32_t total = 0;
  for (size_t i = 0; i < samples; ++i) {
    total += analogRead(pin);
    delay(2);
  }
  float center = static_cast<float>(total) / static_cast<float>(samples);
  return constrain(center, static_cast<float>(ANALOG_MIN), static_cast<float>(ANALOG_MAX));
}

static float readFiltered(int pin, EmaFilter &filter) {
  int raw = analogRead(pin);
  raw = constrain(raw, ANALOG_MIN, ANALOG_MAX);
  return filter.update(static_cast<float>(raw));
}

static int mapCenteredAxis(float rawSample, float center, bool invert = false, int trimUs = 0) {
  float offset = rawSample - center;
  float span = (offset >= 0.0f)
                 ? (static_cast<float>(ANALOG_MAX) - center)
                 : (center - static_cast<float>(ANALOG_MIN));
  if (span < 1.0f) span = 1.0f;
  float centered = constrain(offset / span, -1.0f, 1.0f);
  if (invert) centered = -centered;

  if (fabsf(centered) < DEADZONE_FRACTION) {
    centered = 0.0f;
  } else {
    float sign = (centered < 0.0f) ? -1.0f : 1.0f;
    float magnitude = (fabsf(centered) - DEADZONE_FRACTION) / (1.0f - DEADZONE_FRACTION);
    centered = sign * constrain(magnitude, 0.0f, 1.0f);
  }

  int rcValue = RC_CENTER + static_cast<int>(centered * RC_HALF_SPAN) + trimUs;
  return constrain(rcValue, RC_MIN, RC_MAX);
}



//this is new function  for throttel where 0->1000 and 1850->2000
static int mapThrottleAxis(float rawSample, bool invert = false) {
  // Limit input to 0 → 1850 only
  float clamped = constrain(rawSample, 0.0f, 1850.0f);

  // Normalize 0 → 1
  float normalized = clamped / 1850.0f;

  if (invert) normalized = 1.0f - normalized;

  int rcValue = RC_MIN + (int)(normalized * (RC_MAX - RC_MIN));
  return constrain(rcValue, RC_MIN, RC_MAX);
}



/*
this is old function for the throttel because where 0->1000 mapped to 4095->2000

static int mapThrottleAxis(float rawSample, bool invert = false) {
  float span = static_cast<float>(ANALOG_MAX - ANALOG_MIN);
  float normalized = (rawSample - ANALOG_MIN) / span;      // 0.0 .. 1.0
  normalized = constrain(normalized, 0.0f, 1.0f);
  if (invert) normalized = 1.0f - normalized;
  int rcValue = RC_MIN + static_cast<int>(normalized * (RC_MAX - RC_MIN));
  return constrain(rcValue, RC_MIN, RC_MAX);
}

*/

/* 

//THIS is version 1 toggle function

static int readSwitchChannel() {
  static int channelValue = RC_MIN;
  static bool lastPressed = false;
  static uint32_t lastToggleMs = 0;

  bool pressed = (digitalRead(SWITCH_PIN) == LOW);
  uint32_t now = millis();

  if (pressed && !lastPressed && (now - lastToggleMs) > static_cast<uint32_t>(SWITCH_DEBOUNCE_MS)) {
    channelValue = (channelValue == RC_MIN) ? RC_MAX : RC_MIN;
    lastToggleMs = now;
  }

  lastPressed = pressed;
  return channelValue;
}

static int readSwitchChannel2() {
  static int channelValue = RC_MIN;
  static bool lastPressed = false;
  static uint32_t lastToggleMs = 0;

  bool pressed = (digitalRead(SWITCH2_PIN) == LOW);
  uint32_t now = millis();

  if (pressed && !lastPressed && (now - lastToggleMs) > SWITCH_DEBOUNCE_MS) {
    channelValue = (channelValue == RC_MIN) ? RC_MAX : RC_MIN;
    lastToggleMs = now;
  }

  lastPressed = pressed;
  return channelValue;
}
*/



static int readSwitchChannel() {
  static bool stableState = (digitalRead(SWITCH_PIN) == LOW);
  static bool lastRawState = (digitalRead(SWITCH_PIN) == LOW);
  static uint32_t lastRawChangeMs = millis();

  bool rawState = (digitalRead(SWITCH_PIN) == LOW);
  uint32_t now = millis();

  if (rawState != lastRawState) {
    lastRawState = rawState;
    lastRawChangeMs = now;
  } else if ((now - lastRawChangeMs) >= static_cast<uint32_t>(SWITCH_DEBOUNCE_MS)) {
    stableState = rawState;
  }

  return stableState ? RC_MAX : RC_MIN;
}

static int readSwitchChannel2() {
  static bool stableState = (digitalRead(SWITCH2_PIN) == LOW);
  static bool lastRawState = (digitalRead(SWITCH2_PIN) == LOW);
  static uint32_t lastRawChangeMs = millis();

  bool rawState = (digitalRead(SWITCH2_PIN) == LOW);
  uint32_t now = millis();

  if (rawState != lastRawState) {
    lastRawState = rawState;
    lastRawChangeMs = now;
  } else if ((now - lastRawChangeMs) >= static_cast<uint32_t>(SWITCH_DEBOUNCE_MS)) {
    stableState = rawState;
  }

  return stableState ? RC_MAX : RC_MIN;
}



void setup() {
  Serial.begin(115200);
  pinMode(SWITCH_PIN, INPUT_PULLUP);
  pinMode(SWITCH2_PIN, INPUT_PULLUP);
  tx.begin(true);
#if defined(ESP32) || defined(ESP_PLATFORM)
  analogReadResolution(12);
#endif
  centers.yaw = measureStickCenter(JOY1_Y_PIN);
  centers.roll = measureStickCenter(JOY2_X_PIN);
  centers.pitch = measureStickCenter(JOY2_Y_PIN);
}

void loop() {
  static uint32_t lastSendMs = 0;
  static EmaFilter yawFilter;
  static EmaFilter throttleFilter;
  static EmaFilter rollFilter;
  static EmaFilter pitchFilter;

  static EmaFilter pot1Filter;
  static EmaFilter pot2Filter;

  uint32_t now = millis();
  if (now - lastSendMs < SEND_INTERVAL_MS) {
    tx.update();
    return;
  }
  lastSendMs = now;

  float yawSample = readFiltered(JOY1_Y_PIN, yawFilter);
  float throttleSample = readFiltered(JOY1_X_PIN, throttleFilter);
  float rollSample = readFiltered(JOY2_X_PIN, rollFilter);
  float pitchSample = readFiltered(JOY2_Y_PIN, pitchFilter);
  float pot1Sample = readFiltered(POT1_PIN, pot1Filter);
  float pot2Sample = readFiltered(POT2_PIN, pot2Filter);
  int ch7 = mapThrottleAxis(pot1Sample, false);
  int ch8 = mapThrottleAxis(pot2Sample, false);


  int channels[8];
  channels[0] = mapCenteredAxis(rollSample, centers.roll, false, trims.roll);
  channels[1] = mapCenteredAxis(pitchSample, centers.pitch, true, trims.pitch);
  channels[2] = mapThrottleAxis(throttleSample, true);
  channels[3] = mapCenteredAxis(yawSample, centers.yaw, false, trims.yaw);
  channels[4] = readSwitchChannel();                // aux switch
  channels[5] = readSwitchChannel2();  // new AUX switch i.e switch2
  channels[6] = ch7; // AUX3
  channels[7] = ch8; // AUX4

  for (uint8_t i = 0; i < 8; ++i) {
    tx.setChannel(i, channels[i]);
  }
  tx.commit();

  Serial.print("RC:");
  for (uint8_t i = 0; i < 8; ++i) {
    Serial.print(' ');
    Serial.print(channels[i]);
  }
  Serial.println();

  tx.update();
}

