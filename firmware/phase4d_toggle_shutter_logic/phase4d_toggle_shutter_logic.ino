// Phase 4D: test one shutter event per GPIO13 toggle cycle.

#include <Arduino.h>

static const uint8_t SHUTTER_SWITCH_PIN = 13;
static const unsigned long DEBOUNCE_MS = 50;

int stableState = HIGH;
int lastRawState = HIGH;
unsigned long lastRawChangeMs = 0;
bool shutterArmed = false;

void setup() {
  Serial.begin(115200);
  delay(800);

  pinMode(SHUTTER_SWITCH_PIN, INPUT_PULLUP);

  stableState = digitalRead(SHUTTER_SWITCH_PIN);
  lastRawState = stableState;
  shutterArmed = (stableState == HIGH);

  Serial.println();
  Serial.println("======================================");
  Serial.println(" CHOTU DIGICAM - PHASE 4D TEST");
  Serial.println(" MAINTAINED TOGGLE SHUTTER LOGIC");
  Serial.println("======================================");
  Serial.println("[SAFE] Camera, Wi-Fi and SD are not initialized.");

  if (shutterArmed) {
    Serial.println("[SHUTTER] OFF / READY");
    Serial.println("[SHUTTER] Flip ON to generate one shutter event.");
  } else {
    Serial.println("[SHUTTER] ON at startup; no photo event generated.");
    Serial.println("[SHUTTER] Flip OFF to arm the shutter.");
  }
}

void loop() {
  const int rawState = digitalRead(SHUTTER_SWITCH_PIN);

  if (rawState != lastRawState) {
    lastRawState = rawState;
    lastRawChangeMs = millis();
  }

  if ((millis() - lastRawChangeMs) >= DEBOUNCE_MS &&
      rawState != stableState) {
    stableState = rawState;

    if (stableState == HIGH) {
      shutterArmed = true;
      Serial.println("[SHUTTER] OFF / READY — next ON transition will capture.");
    } else {
      if (shutterArmed) {
        shutterArmed = false;
        Serial.println("[SHUTTER EVENT] One photo would be captured here.");
      } else {
        Serial.println("[SHUTTER] ON / already used — flip OFF to rearm.");
      }
    }
  }

  delay(5);
}
