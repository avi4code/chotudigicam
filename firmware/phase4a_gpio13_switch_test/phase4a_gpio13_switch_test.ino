// Phase 4A: check the GPIO13 toggle input.

#include <Arduino.h>

static const uint8_t SHUTTER_SWITCH_PIN = 13;
static const unsigned long DEBOUNCE_MS = 40;

int stableState = HIGH;
int lastRawState = HIGH;
unsigned long lastChangeMs = 0;

void setup() {
  Serial.begin(115200);
  delay(800);

  pinMode(SHUTTER_SWITCH_PIN, INPUT_PULLUP);

  stableState = digitalRead(SHUTTER_SWITCH_PIN);
  lastRawState = stableState;

  Serial.println();
  Serial.println("================================");
  Serial.println(" CHOTU DIGICAM - PHASE 4A TEST");
  Serial.println(" GPIO13 TOGGLE INPUT ONLY");
  Serial.println("================================");
  Serial.println("[SAFE] Camera, Wi-Fi and SD are not initialized.");

  if (stableState == LOW) {
    Serial.println("[SWITCH] Position 2 / ACTIVE (GPIO13 LOW)");
  } else {
    Serial.println("[SWITCH] Position 1 / INACTIVE (GPIO13 HIGH)");
  }
  Serial.println("[TEST] Move the toggle and watch for state changes.");
}

void loop() {
  const int rawState = digitalRead(SHUTTER_SWITCH_PIN);

  if (rawState != lastRawState) {
    lastRawState = rawState;
    lastChangeMs = millis();
  }

  if ((millis() - lastChangeMs) >= DEBOUNCE_MS &&
      rawState != stableState) {
    stableState = rawState;

    if (stableState == LOW) {
      Serial.println("[SWITCH] Position 2 / ACTIVE (GPIO13 LOW)");
    } else {
      Serial.println("[SWITCH] Position 1 / INACTIVE (GPIO13 HIGH)");
    }
  }

  delay(5);
}
