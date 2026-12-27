/*
  Chotu DigiCam — Phase 4A: GPIO13 shutter-switch input test
  Board: AI Thinker ESP32-CAM

  TEST ONLY:
  - Reads one maintained toggle-switch pole on GPIO13.
  - Prints state changes to Serial Monitor.
  - Does not initialize camera, Wi-Fi or microSD.
  - Does not capture, save, format, delete or modify files.

  Wiring (power OFF while connecting):
    GPIO13 -> switch terminal C (common)
    GND    -> switch terminal A
    B, D, E, F remain unconnected

  Based on the owner's continuity test:
    Position 1: C-E and D-F connected (GPIO13 should read HIGH)
    Position 2: A-C and B-D connected (GPIO13 should read LOW)
*/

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
