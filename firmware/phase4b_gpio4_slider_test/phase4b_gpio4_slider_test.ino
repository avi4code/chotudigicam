/*
  Chotu DigiCam — Phase 4B: GPIO4 slider-switch input test
  Board: AI Thinker ESP32-CAM

  ISOLATED INPUT TEST ONLY:
  - Reads one pole of the maintained slider switch on GPIO4.
  - Reports stable state changes to Serial Monitor.
  - Does not initialize camera, Wi-Fi or microSD.
  - Does not capture photos or access card files.

  GPIO4 is also associated with the onboard flash LED.
  This test uses INPUT_PULLUP and a switch-to-GND connection.
  The onboard LED may behave unexpectedly; stop if it stays lit,
  the board resets, or the input is unstable.

  Wiring (disconnect all power first):
    GPIO4 -> slider terminal C (common)
    GND   -> slider terminal A
    B, D, E, F remain unconnected

  Based on the owner's continuity readings:
    Position 1: A-C connected -> GPIO4 LOW / ACTIVE
    Position 2: C-E connected -> GPIO4 HIGH / INACTIVE
*/

#include <Arduino.h>

static const uint8_t WIFI_SLIDER_PIN = 4;
static const unsigned long DEBOUNCE_MS = 40;

int stableState = HIGH;
int lastRawState = HIGH;
unsigned long lastChangeMs = 0;

void printState(int state) {
  if (state == LOW) {
    Serial.println("[SLIDER] Position 1 / ACTIVE (GPIO4 LOW)");
  } else {
    Serial.println("[SLIDER] Position 2 / INACTIVE (GPIO4 HIGH)");
  }
}

void setup() {
  Serial.begin(115200);
  delay(800);

  pinMode(WIFI_SLIDER_PIN, INPUT_PULLUP);

  stableState = digitalRead(WIFI_SLIDER_PIN);
  lastRawState = stableState;

  Serial.println();
  Serial.println("================================");
  Serial.println(" CHOTU DIGICAM - PHASE 4B TEST");
  Serial.println(" GPIO4 SLIDER INPUT ONLY");
  Serial.println("================================");
  Serial.println("[SAFE] Camera, Wi-Fi and SD are not initialized.");
  Serial.println("[NOTE] GPIO4 is associated with the onboard flash LED.");
  printState(stableState);
  Serial.println("[TEST] Move the slider and watch for state changes.");
}

void loop() {
  const int rawState = digitalRead(WIFI_SLIDER_PIN);

  if (rawState != lastRawState) {
    lastRawState = rawState;
    lastChangeMs = millis();
  }

  if ((millis() - lastChangeMs) >= DEBOUNCE_MS &&
      rawState != stableState) {
    stableState = rawState;
    printState(stableState);
  }

  delay(5);
}
