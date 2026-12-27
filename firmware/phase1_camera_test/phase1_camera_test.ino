/*
  Chotu DigiCam — Phase 1: Camera bring-up
  Board: AI Thinker ESP32-CAM
  Sensor target: OV3660

  This test initializes the camera and repeatedly captures JPEG frames.
  It does not use Wi-Fi or microSD yet.

  Upload with GPIO0 connected to GND, then disconnect GPIO0 from GND
  and reset the board for normal operation.
*/

#include <Arduino.h>
#include "esp_camera.h"

// AI Thinker ESP32-CAM camera pin map
#define CAM_PIN_PWDN     32
#define CAM_PIN_RESET    -1
#define CAM_PIN_XCLK      0
#define CAM_PIN_SIOD     26
#define CAM_PIN_SIOC     27

#define CAM_PIN_Y9       35
#define CAM_PIN_Y8       34
#define CAM_PIN_Y7       39
#define CAM_PIN_Y6       36
#define CAM_PIN_Y5       21
#define CAM_PIN_Y4       19
#define CAM_PIN_Y3       18
#define CAM_PIN_Y2        5

#define CAM_PIN_VSYNC    25
#define CAM_PIN_HREF     23
#define CAM_PIN_PCLK     22

static bool initializeCamera() {
  camera_config_t config = {};
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;

  config.pin_d0 = CAM_PIN_Y2;
  config.pin_d1 = CAM_PIN_Y3;
  config.pin_d2 = CAM_PIN_Y4;
  config.pin_d3 = CAM_PIN_Y5;
  config.pin_d4 = CAM_PIN_Y6;
  config.pin_d5 = CAM_PIN_Y7;
  config.pin_d6 = CAM_PIN_Y8;
  config.pin_d7 = CAM_PIN_Y9;

  config.pin_xclk = CAM_PIN_XCLK;
  config.pin_pclk = CAM_PIN_PCLK;
  config.pin_vsync = CAM_PIN_VSYNC;
  config.pin_href = CAM_PIN_HREF;
  config.pin_sccb_sda = CAM_PIN_SIOD;
  config.pin_sccb_scl = CAM_PIN_SIOC;
  config.pin_pwdn = CAM_PIN_PWDN;
  config.pin_reset = CAM_PIN_RESET;

  config.xclk_freq_hz = 20000000;
  config.pixel_format = PIXFORMAT_JPEG;
  config.frame_size = psramFound() ? FRAMESIZE_QVGA : FRAMESIZE_QQVGA;
  config.jpeg_quality = 12;
  config.fb_count = 1;
  config.fb_location = psramFound() ? CAMERA_FB_IN_PSRAM : CAMERA_FB_IN_DRAM;
  config.grab_mode = CAMERA_GRAB_WHEN_EMPTY;

  Serial.println("[CAM] Initializing camera...");
  const esp_err_t err = esp_camera_init(&config);

  if (err != ESP_OK) {
    Serial.printf("[ERROR] esp_camera_init failed: 0x%X\n", err);
    return false;
  }

  sensor_t *sensor = esp_camera_sensor_get();
  if (sensor == nullptr) {
    Serial.println("[ERROR] Camera initialized, but sensor handle is null.");
    return false;
  }

  Serial.printf("[CAM] Sensor PID: 0x%04X\n", sensor->id.PID);
  Serial.printf("[CAM] Sensor VER: 0x%02X\n", sensor->id.VER);
  Serial.printf("[CAM] Initial frame size: %d\n", (int)config.frame_size);
  Serial.println("[CAM] Initialization successful.");
  return true;
}

static void captureTestFrame() {
  Serial.println("[CAPTURE] Requesting frame...");
  camera_fb_t *frame = esp_camera_fb_get();

  if (frame == nullptr) {
    Serial.println("[ERROR] Frame capture failed (null frame buffer).");
    return;
  }

  Serial.println("[CAPTURE] Frame received.");
  Serial.printf("[CAPTURE] Format: %s\n",
                frame->format == PIXFORMAT_JPEG ? "JPEG" : "not JPEG");
  Serial.printf("[CAPTURE] Dimensions: %u x %u\n",
                (unsigned int)frame->width,
                (unsigned int)frame->height);
  Serial.printf("[CAPTURE] JPEG bytes: %u\n",
                (unsigned int)frame->len);

  esp_camera_fb_return(frame);
  Serial.println("[CAPTURE] Frame buffer returned.");
}

void setup() {
  Serial.begin(115200);
  delay(1500);

  Serial.println();
  Serial.println("================================");
  Serial.println("       CHOTU DIGICAM");
  Serial.println("       PHASE 1 TEST");
  Serial.println("================================");

  Serial.printf("[SYSTEM] PSRAM: %s\n", psramFound() ? "detected" : "not detected");
  Serial.printf("[SYSTEM] Free heap: %u bytes\n", (unsigned int)ESP.getFreeHeap());

  if (!initializeCamera()) {
    Serial.println("[FATAL] Camera setup did not complete.");
    Serial.println("[FATAL] Check power, ribbon seating, board selection and sensor.");
    return;
  }

  Serial.println("[SYSTEM] Camera test running. Capturing one frame every 5 seconds.");
}

void loop() {
  static bool cameraReady = false;
  static bool setupChecked = false;

  if (!setupChecked) {
    setupChecked = true;
    sensor_t *sensor = esp_camera_sensor_get();
    cameraReady = (sensor != nullptr);
  }

  if (cameraReady) {
    captureTestFrame();
  }

  delay(5000);
}
