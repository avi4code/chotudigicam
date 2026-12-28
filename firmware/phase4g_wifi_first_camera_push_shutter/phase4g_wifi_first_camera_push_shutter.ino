/*
  Chotu DigiCam — Phase 4G: Wi-Fi first, then camera + push-button shutter
  Board: AI Thinker ESP32-CAM
  Sensor: OV3660

  No microSD access. Photos are kept in RAM and served at /photo.jpg.
  GPIO13 push button: one side to GPIO13, other side to GND.
  INPUT_PULLUP is used; pressed = LOW.

  Upload with GPIO0 connected to GND. After upload, remove GPIO0-GND
  and reset for normal operation.
*/

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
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

static const int SHUTTER_PIN = 13;
static const char *AP_SSID = "CHOTUDIGICAM";
static const char *AP_PASSWORD = "ChangeMe27"; // Change to a private password (8+ chars).

static WebServer server(80);
static bool cameraReady = false;
static bool wifiReady = false;

static uint8_t *latestPhoto = nullptr;
static size_t latestPhotoLength = 0;
static uint32_t photoNumber = 0;

static const char INDEX_HTML[] PROGMEM = R"HTML(
<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<meta name="color-scheme" content="dark">
<title>Chotu DigiCam</title>
<style>
*{box-sizing:border-box}
body{margin:0;padding:24px;background:#111;color:#eee;font-family:Arial,sans-serif;text-align:center}
main{max-width:760px;margin:auto}
h1{letter-spacing:.12em;font-size:clamp(24px,6vw,38px)}
p{color:#aaa}
.frame{margin:24px auto;background:#050505;border:1px solid #444;border-radius:12px;min-height:220px;display:grid;place-items:center;overflow:hidden}
img{display:block;width:100%;height:auto;max-height:70vh;object-fit:contain}
#hint{padding:20px;color:#aaa}
#status{color:#a8d9ad;margin:16px}
small{color:#777}
</style>
</head>
<body>
<main>
<h1>CHOTU DIGICAM</h1>
<p>Camera preview · local Wi-Fi</p>
<div id="status">Waiting for first photo…</div>
<div class="frame">
  <img id="photo" alt="Your latest Chotu photo" style="display:none">
  <div id="hint">Press the physical shutter button to take a photo.</div>
</div>
<small>Keep this page open. It checks for a new photo automatically.</small>
</main>
<script>
const photo=document.getElementById('photo');
const hint=document.getElementById('hint');
const status=document.getElementById('status');
let lastVersion='';
async function refreshPhoto(){
  try{
    const r=await fetch('/status',{cache:'no-store'});
    if(!r.ok)return;
    const s=await r.json();
    if(!s.ready){status.textContent='Camera ready. Press the physical shutter button.';return;}
    const version=String(s.number);
    if(version!==lastVersion){
      lastVersion=version;
      photo.onload=()=>{photo.style.display='block';hint.style.display='none';};
      photo.src='/photo.jpg?v='+version;
      status.textContent='Photo #'+version+' · '+s.bytes+' bytes';
    }
  }catch(e){status.textContent='Waiting for camera…';}
}
refreshPhoto();
setInterval(refreshPhoto,1000);
</script>
</body>
</html>
)HTML";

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
  if (sensor == nullptr) {
    Serial.println("[ERROR] Camera sensor handle is null.");
    return false;
  }

  Serial.printf("[CAM] Sensor PID: 0x%04X\n", sensor->id.PID);
  Serial.printf("[CAM] Resolution: %s\n", psramFound() ? "320x240 QVGA" : "160x120 QQVGA");
  Serial.println("[CAM] Ready.");
  return true;
}

static void capturePhoto() {
  Serial.println("[CAPTURE] Requesting frame...");
  camera_fb_t *frame = esp_camera_fb_get();
  if (frame == nullptr) {
    Serial.println("[ERROR] Frame capture failed.");
    return;
  }

  if (frame->format != PIXFORMAT_JPEG || frame->len == 0) {
    Serial.println("[ERROR] Camera did not return a valid JPEG.");
    esp_camera_fb_return(frame);
    return;
  }

  uint8_t *copy = (uint8_t *)ps_malloc(frame->len);
  if (copy == nullptr) copy = (uint8_t *)malloc(frame->len);

  if (copy == nullptr) {
    Serial.println("[ERROR] Not enough memory to keep photo.");
    esp_camera_fb_return(frame);
    return;
  }

  memcpy(copy, frame->buf, frame->len);
  const size_t copiedLength = frame->len;
  const uint16_t capturedWidth = frame->width;
  const uint16_t capturedHeight = frame->height;
  esp_camera_fb_return(frame);

  if (latestPhoto != nullptr) free(latestPhoto);
  latestPhoto = copy;
  latestPhotoLength = copiedLength;
  photoNumber++;

  Serial.printf("[CAPTURE] Photo #%lu captured: %u x %u, %u bytes\n",
                (unsigned long)photoNumber,
                (unsigned int)capturedWidth,
                (unsigned int)capturedHeight,
                (unsigned int)latestPhotoLength);
  Serial.println("[CAPTURE] Latest photo is available at http://192.168.4.1/photo.jpg");
}

static void handleRoot() {
  server.send_P(200, "text/html; charset=utf-8", INDEX_HTML);
}

static void handleStatus() {
  String json = "{\"ready\":";
  json += (latestPhoto != nullptr && latestPhotoLength > 0) ? "true" : "false";
  json += ",\"number\":";
  json += String(photoNumber);
  json += ",\"bytes\":";
  json += String((unsigned int)latestPhotoLength);
  json += "}";
  server.send(200, "application/json", json);
}

static void handlePhoto() {
  if (latestPhoto == nullptr || latestPhotoLength == 0) {
    server.send(404, "text/plain", "No photo yet. Press the physical shutter button.");
    return;
  }

  server.sendHeader("Cache-Control", "no-store, no-cache, must-revalidate");
  server.setContentLength(latestPhotoLength);
  server.send(200, "image/jpeg", "");
  WiFiClient client = server.client();
  client.write(latestPhoto, latestPhotoLength);
}

static void startWebServer() {
  server.on("/", HTTP_GET, handleRoot);
  server.on("/status", HTTP_GET, handleStatus);
  server.on("/photo.jpg", HTTP_GET, handlePhoto);
  server.onNotFound([]() {
    server.send(404, "text/plain", "Open http://192.168.4.1/");
  });
  server.begin();
  Serial.println("[HTTP] Web server started on port 80.");
}

static void updateShutterButton() {
  static int lastRaw = HIGH;
  static int stableState = HIGH;
  static uint32_t lastChange = 0;

  const int raw = digitalRead(SHUTTER_PIN);
  if (raw != lastRaw) {
    lastRaw = raw;
    lastChange = millis();
  }

  if ((millis() - lastChange) >= 45 && raw != stableState) {
    stableState = raw;
    if (stableState == LOW) {
      Serial.println("[SHUTTER] Button pressed.");
      capturePhoto();
    } else {
      Serial.println("[SHUTTER] Button released.");
    }
  }
}

void setup() {
  Serial.begin(115200);
  delay(1500);

  pinMode(SHUTTER_PIN, INPUT_PULLUP);

  Serial.println();
  Serial.println("==========================================");
  Serial.println("          CHOTU DIGICAM - PHASE 4G");
  Serial.println("       WIFI FIRST + CAMERA + PUSH SHUTTER");
  Serial.println("==========================================");
  Serial.println("[SAFE] SD_MMC is not included or initialized.");
  Serial.println("[SHUTTER] GPIO13 button to GND; press to capture.");

  Serial.printf("[SYSTEM] PSRAM: %s\n", psramFound() ? "detected" : "not detected");
  Serial.printf("[SYSTEM] Free heap: %u bytes\n", (unsigned int)ESP.getFreeHeap());

  // Start Wi-Fi before camera initialisation to isolate startup behaviour.
  Serial.println("[WIFI] Starting access point...");
  WiFi.mode(WIFI_AP);
  WiFi.setSleep(false);
  wifiReady = WiFi.softAP(AP_SSID, AP_PASSWORD, 1, false, 2);
  if (!wifiReady) {
    Serial.println("[FATAL] Wi-Fi access point failed to start.");
    return;
  }

  Serial.println("[WIFI] Access point started.");
  Serial.printf("[WIFI] SSID: %s\\n", AP_SSID);
  Serial.printf("[WIFI] IP: %s\\n", WiFi.softAPIP().toString().c_str());
  startWebServer();
  Serial.println("[WIFI] AP and HTTP server are running.");

  cameraReady = initializeCamera();
  if (!cameraReady) {
    Serial.println("[FATAL] Camera initialization failed; Wi-Fi remains available.");
    return;
  }

    Serial.println("[READY] Connect phone and open http://192.168.4.1/");
}

void loop() {
  if (cameraReady) updateShutterButton();
  if (wifiReady) server.handleClient();
  delay(2);
}
