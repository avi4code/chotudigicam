// Phase 4B: test GPIO4 as a slider input; this pin is also the flash LED.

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
