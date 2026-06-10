#include "esp_camera.h"
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <WebServer.h>
#include <HTTPClient.h>

// ===== AI-Thinker ESP32-CAM Pin Map =====
#define PWDN_GPIO_NUM     32
#define RESET_GPIO_NUM    -1
#define XCLK_GPIO_NUM      0
#define SIOD_GPIO_NUM     26
#define SIOC_GPIO_NUM     27
#define Y9_GPIO_NUM       35
#define Y8_GPIO_NUM       34
#define Y7_GPIO_NUM       39
#define Y6_GPIO_NUM       36
#define Y5_GPIO_NUM       21
#define Y4_GPIO_NUM       19
#define Y3_GPIO_NUM       18
#define Y2_GPIO_NUM        5
#define VSYNC_GPIO_NUM    25
#define HREF_GPIO_NUM     23
#define PCLK_GPIO_NUM     22

#define FLASH_LED_PIN      4

const char* ssid     = "LAPTOP-GUCKS";
const char* password = "Dava3577@";  

const char* API_BASE = "https://autofeedapi-gbgkhge5dpehhccy.eastasia-01.azurewebsites.net";

WebServer server(80);

void initCamera() {
  camera_config_t config;
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer   = LEDC_TIMER_0;
  config.pin_d0       = Y2_GPIO_NUM;
  config.pin_d1       = Y3_GPIO_NUM;
  config.pin_d2       = Y4_GPIO_NUM;
  config.pin_d3       = Y5_GPIO_NUM;
  config.pin_d4       = Y6_GPIO_NUM;
  config.pin_d5       = Y7_GPIO_NUM;
  config.pin_d6       = Y8_GPIO_NUM;
  config.pin_d7       = Y9_GPIO_NUM;
  config.pin_xclk     = XCLK_GPIO_NUM;
  config.pin_pclk     = PCLK_GPIO_NUM;
  config.pin_vsync    = VSYNC_GPIO_NUM;
  config.pin_href     = HREF_GPIO_NUM;
  config.pin_sscb_sda = SIOD_GPIO_NUM;
  config.pin_sscb_scl = SIOC_GPIO_NUM;
  config.pin_pwdn     = PWDN_GPIO_NUM;
  config.pin_reset    = RESET_GPIO_NUM;
  config.xclk_freq_hz = 16000000;  // Reduced from 20MHz to 16MHz for stability
  config.pixel_format = PIXFORMAT_JPEG;
  config.frame_size   = FRAMESIZE_SVGA;  // Increased to 800x600 for better quality
  config.jpeg_quality = 12;  // Better quality (lower = better)
  config.fb_count     = 2;  // Increased buffer for smoother capture

  esp_err_t err = esp_camera_init(&config);
  if (err != ESP_OK) {
    Serial.printf("Camera init FAILED: 0x%x\n", err);
  } else {
    Serial.println("Camera init OK");

    // Adjust sensor settings
    sensor_t * s = esp_camera_sensor_get();
    if (s) {
      s->set_brightness(s, 0);     // -2 to 2
      s->set_contrast(s, 0);       // -2 to 2
      s->set_saturation(s, 0);     // -2 to 2
      s->set_special_effect(s, 0); // 0 to 6 (0 = No Effect)
      s->set_whitebal(s, 1);       // 0 = disable , 1 = enable
      s->set_awb_gain(s, 1);       // 0 = disable , 1 = enable
      s->set_wb_mode(s, 0);        // 0 to 4 - if awb_gain enabled (0 = Auto)
      s->set_exposure_ctrl(s, 1);  // 0 = disable , 1 = enable
      s->set_aec2(s, 0);           // 0 = disable , 1 = enable
      s->set_ae_level(s, 0);       // -2 to 2
      s->set_aec_value(s, 300);    // 0 to 1200
      s->set_gain_ctrl(s, 1);      // 0 = disable , 1 = enable
      s->set_agc_gain(s, 0);       // 0 to 30
      s->set_gainceiling(s, (gainceiling_t)0);  // 0 to 6
      s->set_bpc(s, 0);            // 0 = disable , 1 = enable
      s->set_wpc(s, 1);            // 0 = disable , 1 = enable
      s->set_raw_gma(s, 1);        // 0 = disable , 1 = enable
      s->set_lenc(s, 1);           // 0 = disable , 1 = enable
      s->set_hmirror(s, 0);        // 0 = disable , 1 = enable
      s->set_vflip(s, 0);           // 0 = disable , 1 = enable
      s->set_dcw(s, 1);            // 0 = disable , 1 = enable
      s->set_colorbar(s, 0);       // 0 = disable , 1 = enable
    }
  }
}

// GET / — home page with capture button
void handleRoot() {
  String html = "<!DOCTYPE html><html><head><meta charset='utf-8'>"
    "<meta name='viewport' content='width=device-width,initial-scale=1'>"
    "<title>ESP32-CAM AutoFeed</title>"
    "<style>"
    "body{font-family:Arial;text-align:center;background:#111;color:#fff;margin-top:30px}"
    "img{max-width:90%;border:2px solid #444;margin:10px}"
    "button{font-size:20px;padding:15px 40px;margin:10px;cursor:pointer;"
    "background:#0af;border:none;color:#fff;border-radius:8px}"
    "button:hover{background:#08d}"
    "</style></head><body>"
    "<h1>ESP32-CAM AutoFeed</h1>"
    "<button onclick=\"document.getElementById('img').src='/capture?'+Date.now()\">Capture</button><br>"
    "<img id='img' src='/capture' />"
    "</body></html>";
  server.send(200, "text/html", html);
}

// Upload photo to backend API as multipart/form-data
bool uploadToServer(const char* apiBase, int barnId, const char* description, uint8_t* buf, size_t len) {
  WiFiClientSecure client;
  client.setInsecure();
  HTTPClient http;
  String url = String(apiBase) + "/api/BarnImage/" + String(barnId) + "/upload";
  Serial.print("Uploading to: "); Serial.println(url);

  if (!http.begin(client, url)) {
    Serial.println("Upload: http.begin failed");
    return false;
  }

  // Build multipart/form-data
  String boundary = "----ESP32CAMBoundary";
  http.addHeader("Content-Type", "multipart/form-data; boundary=" + boundary);
  http.setTimeout(30000);

  // Part 1: description
  String head = "--" + boundary + "\r\n"
    "Content-Disposition: form-data; name=\"description\"\r\n\r\n" +
    String(description) + "\r\n";

  // Part 2: file
  head += "--" + boundary + "\r\n"
    "Content-Disposition: form-data; name=\"file\"; filename=\"capture.jpg\"\r\n"
    "Content-Type: image/jpeg\r\n\r\n";

  String tail = "\r\n--" + boundary + "--\r\n";

  size_t totalLen = head.length() + len + tail.length();
  uint8_t* payload = (uint8_t*)malloc(totalLen);
  if (!payload) {
    Serial.println("Upload: malloc failed");
    http.end();
    return false;
  }

  memcpy(payload, head.c_str(), head.length());
  memcpy(payload + head.length(), buf, len);
  memcpy(payload + head.length() + len, tail.c_str(), tail.length());

  int code = http.POST(payload, totalLen);
  free(payload);

  Serial.printf("Upload result: HTTP %d\n", code);
  http.end();
  client.stop();
  return (code >= 200 && code < 300);
}

// GET /capture — capture, optionally upload to API
void handleCapture() {
  Serial.println("=== Capture Request ===");

  // Flush all stale frames to ensure fresh capture
  Serial.println("Flushing stale frames...");
  for (int i = 0; i < 5; i++) {
    camera_fb_t* old = esp_camera_fb_get();
    if (old) {
      esp_camera_fb_return(old);
      Serial.printf("Flushed frame %d\n", i);
    } else {
      Serial.println("No more stale frames");
      break;
    }
  }

  digitalWrite(FLASH_LED_PIN, HIGH);
  Serial.println("Flash ON");
  delay(150);

  Serial.println("Capturing new frame...");
  camera_fb_t* fb = esp_camera_fb_get();
  digitalWrite(FLASH_LED_PIN, LOW);
  Serial.println("Flash OFF");

  if (!fb) {
    Serial.println("Capture FAILED - fb is null");
    server.send(500, "text/plain", "Camera capture failed!");
    return;
  }

  Serial.printf("Captured SUCCESS: %d bytes (%dx%d)\n", fb->len, fb->width, fb->height);

  // If called with params from ESP8266, upload to API
  if (server.hasArg("barnId") && server.hasArg("description")) {
    int barnId = server.arg("barnId").toInt();
    String desc = server.arg("description");
    Serial.printf("Upload request: barnId=%d, description=%s\n", barnId, desc.c_str());

    bool ok = uploadToServer(API_BASE, barnId, desc.c_str(), fb->buf, fb->len);
    esp_camera_fb_return(fb);

    if (ok) {
      Serial.println("Upload SUCCESS");
      server.send(200, "text/plain", "Captured and uploaded OK");
    } else {
      Serial.println("Upload FAILED");
      server.send(500, "text/plain", "Captured but upload failed");
    }
    return;
  }

  // Otherwise just return the image (for browser preview)
  Serial.println("Returning image for browser preview");
  server.sendHeader("Content-Disposition", "inline; filename=capture.jpg");
  server.send_P(200, "image/jpeg", (const char*)fb->buf, fb->len);
  esp_camera_fb_return(fb);
  Serial.println("=== Capture Complete ===");
}

void setup() {
  Serial.begin(115200);
  Serial.println();

  pinMode(FLASH_LED_PIN, OUTPUT);
  digitalWrite(FLASH_LED_PIN, LOW);

  initCamera();

  WiFi.begin(ssid, password);
  Serial.print("Connecting WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println(" OK!");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/capture", handleCapture);
  server.begin();

  Serial.println("=================================");
  Serial.println("ESP32-CAM ready at:");
  Serial.print("  http://");
  Serial.println(WiFi.localIP());
  Serial.println("=================================");
}

void loop() {
  server.handleClient();
  delay(10);  // Small delay to prevent watchdog reset and allow WiFi to breathe
}
