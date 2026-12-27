/*
  CHOTU DIGICAM - PHASE 4C
  GPIO4-UNTOUCHED DIAGNOSTIC

  Purpose:
  - Check the onboard flash LED with GPIO4 left untouched by this sketch.
  - Confirm that the ESP32-CAM boots and Serial remains operational.

  This sketch intentionally does NOT:
  - call pinMode() or digitalWrite() on GPIO4
  - initialize the camera, Wi-Fi, or microSD
  - connect to or read either physical switch

  Hardware:
  - AI Thinker ESP32-CAM
  - FTDI UART for upload and Serial Monitor
  - No switch wires connected
*/

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println("================================");
  Serial.println(" CHOTU DIGICAM - PHASE 4C TEST");
  Serial.println(" GPIO4 UNTOUCHED DIAGNOSTIC");
  Serial.println("================================");
  Serial.println("[SAFE] Camera, Wi-Fi and SD are not initialized.");
  Serial.println("[SAFE] This sketch does not configure GPIO4.");
  Serial.println("[TEST] Observe the white flash LED.");
}

void loop() {
  static unsigned long lastReport = 0;
  const unsigned long now = millis();

  if (now - lastReport >= 2000) {
    lastReport = now;
    Serial.println("[RUNNING] GPIO4 remains untouched by this sketch.");
  }
}
