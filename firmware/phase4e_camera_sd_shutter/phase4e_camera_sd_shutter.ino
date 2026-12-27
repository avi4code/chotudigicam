/*
  Chotu DigiCam — Phase 4E: physical shutter + camera + microSD + Wi-Fi gallery
  Board: AI Thinker ESP32-CAM
  Camera: OV3660
  Storage: SD_MMC, 1-bit mode

  Controls:
    GPIO13 maintained toggle, INPUT_PULLUP
    OFF (HIGH) -> ON (LOW): capture and save exactly one JPEG
    ON (LOW) -> OFF (HIGH): rearm for the next photo
    If switch is ON during startup, no photo is taken; move it OFF first.

  Wiring:
    GPIO13 -> toggle terminal C
    GND    -> toggle terminal A
    B, D, E, F unused
    Keep the metal slider disconnected.

  Storage safety:
    - Never formats or deletes files.
    - Scans for an unused /CHOTUxxxxx.JPG name before opening.
    - Uses FILE_APPEND only after confirming the name does not exist.
    - Stops saving if SD mount fails.
  
  Wi-Fi:
    AP SSID: CHOTUDIGICAM
    Change AP_PASSWORD to your own private password (8+ characters).
    Phone gallery: http://192.168.4.1/
*/

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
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

static const uint8_t SHUTTER_SWITCH_PIN = 13;
static const unsigned long DEBOUNCE_MS = 50;

static const char *AP_SSID = "CHOTUDIGICAM";
static const char *AP_PASSWORD = "ChangeMe27"; // CHANGE to a private password, 8+ characters.

static WebServer server(80);

static bool cameraReady = false;
static bool sdReady = false;
static bool wifiReady = false;

static int stableSwitchState = HIGH;
static int lastRawSwitchState = HIGH;
static unsigned long lastRawChangeMs = 0;
static bool shutterArmed = false;

static const char INDEX_HTML[] PROGMEM = R"HTML(
<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<meta name="color-scheme" content="dark">
<title>Chotu DigiCam</title>
<style>
:root{font-family:Arial,sans-serif;background:#111;color:#f3f3f3}
body{margin:0;padding:22px;max-width:900px;margin-inline:auto}
h1{letter-spacing:.08em;margin-bottom:6px}
.sub{color:#aaa;margin-top:0}
#status{color:#9bd7a5;margin:18px 0}
#gallery{display:grid;grid-template-columns:repeat(auto-fill,minmax(145px,1fr));gap:14px}
.card{background:#202020;border:1px solid #383838;border-radius:10px;padding:10px;min-width:0}
.card img{width:100%;aspect-ratio:4/3;object-fit:contain;background:#080808;border-radius:6px}
.name{font-size:12px;overflow-wrap:anywhere;color:#ccc;margin:8px 0}
a{color:#a9d5ff}
.actions{display:flex;justify-content:space-between;gap:8px;font-size:13px}
button{background:#eee;color:#111;border:0;border-radius:7px;padding:10px 14px;font-weight:bold}
footer{color:#777;font-size:12px;margin-top:24px}
</style>
</head>
<body>
<h1>CHOTU DIGICAM</h1>
<p class="sub">Local photo gallery · microSD</p>
<button onclick="loadPhotos()">Refresh gallery</button>
<div id="status">Loading photos…</div>
<div id="gallery"></div>
<footer>Connect directly to your camera. Internet is not required.</footer>
<script>
async function loadPhotos(){
  const status=document.getElementById('status');
  const gallery=document.getElementById('gallery');
  status.textContent='Reading card…'; gallery.innerHTML='';
  try{
    const response=await fetch('/api/photos');
    if(!response.ok) throw new Error('HTTP '+response.status);
    const photos=await response.json();
    if(!photos.length){status.textContent='No JPEG photos found on the card.';return;}
    status.textContent=photos.length+' photo(s) found';
    for(const name of photos){
      const card=document.createElement('article'); card.className='card';
      const image=document.createElement('img');
      image.loading='lazy'; image.alt=name;
      image.src='/photo?name='+encodeURIComponent(name)+'&inline=1';
      const label=document.createElement('div'); label.className='name'; label.textContent=name;
      const actions=document.createElement('div'); actions.className='actions';
      const view=document.createElement('a'); view.href=image.src; view.target='_blank'; view.textContent='Open';
      const download=document.createElement('a'); download.href='/photo?name='+encodeURIComponent(name); download.textContent='Download';
      actions.append(view,download); card.append(image,label,actions); gallery.append(card);
    }
  }catch(error){status.textContent='Could not load gallery: '+error.message;}
}
loadPhotos();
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
  if (sensor) Serial.printf("[CAM] Sensor PID: 0x%04X\n", sensor->id.PID);
  Serial.printf("[CAM] Resolution: %s\n",
                psramFound() ? "320x240 (QVGA)" : "160x120 (QQVGA)");
  Serial.println("[CAM] Ready.");
  return true;
}

static bool initializeSDCard() {
  Serial.println("[SD] Mounting microSD in 1-bit mode...");
  Serial.println("[SD] No formatting will be attempted.");

  if (!SD_MMC.begin("/sdcard", true)) {
    Serial.println("[ERROR] microSD mount failed. No formatting attempted.");
    return false;
  }

  if (SD_MMC.cardType() == CARD_NONE) {
    Serial.println("[ERROR] No microSD card detected.");
    SD_MMC.end();
    return false;
  }

  Serial.printf("[SD] Capacity: %llu MB\n",
                SD_MMC.cardSize() / (1024ULL * 1024ULL));
  Serial.printf("[SD] Used: %llu MB\n",
                SD_MMC.usedBytes() / (1024ULL * 1024ULL));
  Serial.println("[SD] Mounted. Existing files will not be intentionally changed.");
  return true;
}

static bool isSafePhotoName(const String &name) {
  if (name.length() < 5 || name.length() > 32) return false;
  String lower = name;
  lower.toLowerCase();
  if (!lower.endsWith(".jpg") && !lower.endsWith(".jpeg")) return false;

  for (size_t i = 0; i < name.length(); i++) {
    const char c = name[i];
    if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
          (c >= '0' && c <= '9') || c == '_' || c == '-' || c == '.')) {
      return false;
    }
  }
  return true;
}

static bool findUnusedFilename(char *path, size_t pathSize) {
  for (uint32_t number = 0; number <= 99999; number++) {
    snprintf(path, pathSize, "/CHOTU%05lu.JPG", (unsigned long)number);
    if (!SD_MMC.exists(path)) return true;
  }
  Serial.println("[ERROR] No unused CHOTU filename remains.");
  return false;
}

static void captureAndSavePhoto() {
  if (!cameraReady || !sdReady) {
    Serial.println("[ERROR] Capture blocked: camera or SD is not ready.");
    return;
  }

  Serial.println("[CAPTURE] Requesting OV3660 frame...");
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

  // The filename was checked as unused. FILE_APPEND avoids truncating an existing file.
  File photo = SD_MMC.open(path, FILE_APPEND);
  if (!photo) {
    Serial.printf("[ERROR] Could not create %s\n", path);
    esp_camera_fb_return(frame);
    return;
  }

  const size_t written = photo.write(frame->buf, frame->len);
  photo.flush();
  photo.close();
  esp_camera_fb_return(frame);

  if (written == frame->len) {
    Serial.printf("[SAVED] %s (%u bytes)\n",
                  path, (unsigned int)written);
  } else {
    Serial.printf("[ERROR] Incomplete write to %s: %u of %u bytes\n",
                  path, (unsigned int)written, (unsigned int)frame->len);
    Serial.println("[SD] Stop testing and report this result. No file will be deleted.");
  }
}

static void updateShutterSwitch() {
  const int rawState = digitalRead(SHUTTER_SWITCH_PIN);

  if (rawState != lastRawSwitchState) {
    lastRawSwitchState = rawState;
    lastRawChangeMs = millis();
  }

  if ((millis() - lastRawChangeMs) >= DEBOUNCE_MS &&
      rawState != stableSwitchState) {
    stableSwitchState = rawState;

    if (stableSwitchState == HIGH) {
      shutterArmed = true;
      Serial.println("[SHUTTER] OFF / READY");
    } else if (shutterArmed) {
      shutterArmed = false;
      Serial.println("[SHUTTER] ON — capture requested.");
      captureAndSavePhoto();
    } else {
      Serial.println("[SHUTTER] ON / already used — flip OFF to rearm.");
    }
  }
}

static void handleRoot() {
  server.send_P(200, "text/html; charset=utf-8", INDEX_HTML);
}

static void handlePhotoList() {
  if (!sdReady) {
    server.send(503, "application/json", "[]");
    return;
  }

  File root = SD_MMC.open("/");
  if (!root || !root.isDirectory()) {
    server.send(500, "application/json", "[]");
    return;
  }

  String json = "[";
  bool first = true;
  File file = root.openNextFile();
  while (file) {
    if (!file.isDirectory()) {
      String name = String(file.name());
      const int slash = name.lastIndexOf('/');
      if (slash >= 0) name = name.substring(slash + 1);

      if (isSafePhotoName(name)) {
        if (!first) json += ",";
        json += "\"";
        json += name;
        json += "\"";
        first = false;
      }
    }
    file.close();
    file = root.openNextFile();
  }
  root.close();
  json += "]";
  server.send(200, "application/json", json);
}

static void handlePhoto() {
  if (!sdReady || !server.hasArg("name")) {
    server.send(400, "text/plain", "Missing photo name.");
    return;
  }

  const String name = server.arg("name");
  if (!isSafePhotoName(name)) {
    server.send(400, "text/plain", "Invalid photo name.");
    return;
  }

  const String path = "/" + name;
  File photo = SD_MMC.open(path.c_str(), FILE_READ);
  if (!photo || photo.isDirectory()) {
    if (photo) photo.close();
    server.send(404, "text/plain", "Photo not found.");
    return;
  }

  const bool inlineView = server.hasArg("inline") && server.arg("inline") == "1";
  server.sendHeader("Content-Disposition",
                    String(inlineView ? "inline" : "attachment") +
                    "; filename=\"" + name + "\"");
  server.sendHeader("Cache-Control", "no-store");
  server.streamFile(photo, "image/jpeg");
  photo.close();
}

static void startWebServer() {
  server.on("/", HTTP_GET, handleRoot);
  server.on("/api/photos", HTTP_GET, handlePhotoList);
  server.on("/photo", HTTP_GET, handlePhoto);
  server.onNotFound([]() {
    server.send(404, "text/plain", "Not found. Open http://192.168.4.1/");
  });
  server.begin();
  Serial.println("[HTTP] Web server started on port 80.");
}

void setup() {
  Serial.begin(115200);
  delay(1500);

  Serial.println();
  Serial.println("==========================================");
  Serial.println("          CHOTU DIGICAM - PHASE 4E");
  Serial.println(" SHUTTER + CAMERA + SD + WIFI GALLERY");
  Serial.println("==========================================");

  pinMode(SHUTTER_SWITCH_PIN, INPUT_PULLUP);
  stableSwitchState = digitalRead(SHUTTER_SWITCH_PIN);
  lastRawSwitchState = stableSwitchState;
  lastRawChangeMs = millis();
  shutterArmed = (stableSwitchState == HIGH);

  if (shutterArmed) {
    Serial.println("[SHUTTER] OFF / READY");
  } else {
    Serial.println("[SHUTTER] ON at startup; no photo will be taken.");
    Serial.println("[SHUTTER] Flip OFF to arm.");
  }

  cameraReady = initializeCamera();
  if (!cameraReady) {
    Serial.println("[FATAL] Camera initialization failed. Stopping.");
    return;
  }

  sdReady = initializeSDCard();
  if (!sdReady) {
    Serial.println("[FATAL] SD unavailable. Capture and Wi-Fi gallery are disabled.");
    return;
  }

  WiFi.mode(WIFI_AP);
  WiFi.setSleep(false);
  wifiReady = WiFi.softAP(AP_SSID, AP_PASSWORD, 1, false, 2);
  if (!wifiReady) {
    Serial.println("[FATAL] Could not start Wi-Fi access point.");
    return;
  }

  Serial.println("[WIFI] Access point started.");
  Serial.printf("[WIFI] SSID: %s\n", AP_SSID);
  Serial.printf("[WIFI] IP: %s\n", WiFi.softAPIP().toString().c_str());
  Serial.println("[WIFI] Connect phone, then open http://192.168.4.1/");
  startWebServer();

  Serial.println("[READY] Flip shutter OFF -> ON to take one photo.");
}

void loop() {
  if (cameraReady && sdReady) {
    if (wifiReady) {
      server.handleClient();
    }
    updateShutterSwitch();
  }
  delay(2);
}
