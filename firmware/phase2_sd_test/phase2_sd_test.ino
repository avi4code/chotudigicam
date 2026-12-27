/*
  Chotu DigiCam — Phase 2: Camera + microSD save test
  Board: AI Thinker ESP32-CAM
  Sensor target: OV3660

  IMPORTANT:
  - This sketch does NOT format the card.
  - It does NOT delete or overwrite existing files.
  - It searches for an unused CHOTUxxxxx.JPG filename before creating a photo.
  - If the card cannot be mounted, it stops without changing the card.

  Upload with GPIO0 connected to GND. After upload, disconnect GPIO0
  from GND and reset the board for normal operation.
*/

#include <Arduino.h>
#include "esp_camera.h"
#include "FS.h"
#include "SD_MMC.h"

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

static bool cameraReady = false;
static bool sdReady = false;
static uint32_t nextPhotoNumber = 0;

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
  esp_err_t err = esp_camera_init(&config);
  if (err != ESP_OK) {
    Serial.printf("[ERROR] Camera init failed: 0x%X\n", err);
    return false;
  }

  sensor_t *sensor = esp_camera_sensor_get();
  if (!sensor) {
    Serial.println("[ERROR] Camera sensor handle is null.");
    return false;
  }

  Serial.printf("[CAM] Sensor PID: 0x%04X\n", sensor->id.PID);
  Serial.printf("[CAM] Resolution: %s\n",
                psramFound() ? "320x240 (QVGA)" : "160x120 (QQVGA)");
  Serial.println("[CAM] Ready.");
  return true;
}

static bool initializeSDCard() {
  Serial.println("[SD] Mounting microSD in 1-bit mode...");
  Serial.println("[SD] No formatting will be attempted.");

  // true selects 1-bit mode. This is the usual mode for the AI Thinker board.
  if (!SD_MMC.begin("/sdcard", true)) {
    Serial.println("[ERROR] microSD mount failed.");
    Serial.println("[SD] Card contents have not been intentionally modified.");
    return false;
  }

  uint8_t cardType = SD_MMC.cardType();
  if (cardType == CARD_NONE) {
    Serial.println("[ERROR] No microSD card detected.");
    SD_MMC.end();
    return false;
  }

  const char *typeName = "Unknown";
  if (cardType == CARD_MMC) typeName = "MMC";
  else if (cardType == CARD_SD) typeName = "SDSC";
  else if (cardType == CARD_SDHC) typeName = "SDHC";

  Serial.printf("[SD] Card type: %s\n", typeName);
  Serial.printf("[SD] Capacity: %llu MB\n",
                SD_MMC.cardSize() / (1024ULL * 1024ULL));
  Serial.printf("[SD] Used: %llu MB\n",
                SD_MMC.usedBytes() / (1024ULL * 1024ULL));
  Serial.printf("[SD] Total filesystem size: %llu MB\n",
                SD_MMC.totalBytes() / (1024ULL * 1024ULL));
  Serial.println("[SD] Mounted. Existing files will be left untouched.");
  return true;
}

static bool findUnusedFilename(char *path, size_t pathSize) {
  while (nextPhotoNumber <= 99999) {
    snprintf(path, pathSize, "/CHOTU%05lu.JPG",
             (unsigned long)nextPhotoNumber);
    nextPhotoNumber++;

    if (!SD_MMC.exists(path)) {
      return true;
    }
  }

  Serial.println("[ERROR] No unused filename available.");
  return false;
}

static void captureAndSavePhoto() {
  Serial.println("[CAPTURE] Requesting frame...");
  camera_fb_t *frame = esp_camera_fb_get();

  if (!frame) {
    Serial.println("[ERROR] Camera returned a null frame.");
    return;
  }

  Serial.printf("[CAPTURE] %u x %u, %u bytes\n",
                (unsigned int)frame->width,
                (unsigned int)frame->height,
                (unsigned int)frame->len);

  if (frame->format != PIXFORMAT_JPEG) {
    Serial.println("[ERROR] Frame is not JPEG. Skipping save.");
    esp_camera_fb_return(frame);
    return;
  }

  char path[24];
  if (!findUnusedFilename(path, sizeof(path))) {
    esp_camera_fb_return(frame);
    return;
  }

  // The path was checked to be unused. FILE_APPEND avoids truncating a file.
  File photo = SD_MMC.open(path, FILE_APPEND);
  if (!photo) {
    Serial.printf("[ERROR] Could not create %s\n", path);
    esp_camera_fb_return(frame);
    return;
  }

  size_t written = photo.write(frame->buf, frame->len);
  photo.flush();
  photo.close();
  esp_camera_fb_return(frame);

  if (written == frame->len) {
    Serial.printf("[SAVED] %s (%u bytes)\n",
                  path, (unsigned int)written);
  } else {
    Serial.printf("[ERROR] Incomplete write to %s: %u of %u bytes\n",
                  path, (unsigned int)written,
                  (unsigned int)frame->len);
    Serial.println("[SD] Do not delete anything; report this result.");
  }
}

void setup() {
  Serial.begin(115200);
  delay(1500);

  Serial.println();
  Serial.println("================================");
  Serial.println("       CHOTU DIGICAM");
  Serial.println("       PHASE 2 TEST");
  Serial.println("================================");
  Serial.println("[SAFETY] Existing card files will not be intentionally deleted or overwritten.");

  cameraReady = initializeCamera();
  if (!cameraReady) {
    Serial.println("[FATAL] Camera setup failed. SD test will not continue.");
    return;
  }

  sdReady = initializeSDCard();
  if (!sdReady) {
    Serial.println("[FATAL] SD card unavailable. No formatting was attempted.");
    return;
  }

  Serial.println("[SYSTEM] Camera-to-SD test running.");
  Serial.println("[SYSTEM] One new photo will be saved every 5 seconds.");
}

void loop() {
  if (cameraReady && sdReady) {
    captureAndSavePhoto();
  }
  delay(5000);
}
