#include "base64.h"
#include "esp_camera.h"
#include <WiFi.h>
#include <WiFiClientSecure.h>

// ==========================================
// CONFIGURATION
// ==========================================

const char *ssid = "YOUR_WIFI_SSID";
const char *password = "YOUR_WIFI_PASSWORD";

// Google Gemini API Key
const char *apiKey = "AIzaSyDo02lMDf6HMAKRaCwzdeLcSnHRWlLB_jo";

// API Endpoint
const char *host = "generativelanguage.googleapis.com";
const int httpsPort = 443;

// Pin definition for AI-Thinker ESP32-CAM
#define PWDN_GPIO_NUM 32
#define RESET_GPIO_NUM -1
#define XCLK_GPIO_NUM 0
#define SIOD_GPIO_NUM 26
#define SIOC_GPIO_NUM 27
#define Y9_GPIO_NUM 35
#define Y8_GPIO_NUM 34
#define Y7_GPIO_NUM 39
#define Y6_GPIO_NUM 36
#define Y5_GPIO_NUM 21
#define Y4_GPIO_NUM 19
#define Y3_GPIO_NUM 18
#define Y2_GPIO_NUM 5
#define VSYNC_GPIO_NUM 25
#define HREF_GPIO_NUM 23
#define PCLK_GPIO_NUM 22

// LED Pin (Flashlight)
#define LED_GPIO_NUM 4

WiFiClientSecure client;

void setup() {
  Serial.begin(115200);
  Serial.println();

  // Initialize Camera
  camera_config_t config;
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;
  config.pin_d0 = Y2_GPIO_NUM;
  config.pin_d1 = Y3_GPIO_NUM;
  config.pin_d2 = Y4_GPIO_NUM;
  config.pin_d3 = Y5_GPIO_NUM;
  config.pin_d4 = Y6_GPIO_NUM;
  config.pin_d5 = Y7_GPIO_NUM;
  config.pin_d6 = Y8_GPIO_NUM;
  config.pin_d7 = Y9_GPIO_NUM;
  config.pin_xclk = XCLK_GPIO_NUM;
  config.pin_pclk = PCLK_GPIO_NUM;
  config.pin_vsync = VSYNC_GPIO_NUM;
  config.pin_href = HREF_GPIO_NUM;
  config.pin_sscb_sda = SIOD_GPIO_NUM;
  config.pin_sscb_scl = SIOC_GPIO_NUM;
  config.pin_pwdn = PWDN_GPIO_NUM;
  config.pin_reset = RESET_GPIO_NUM;
  config.xclk_freq_hz = 20000000;
  config.pixel_format = PIXFORMAT_JPEG;

  // Frame size: QVGA (320x240) is usually enough and faster
  if (psramFound()) {
    config.frame_size = FRAMESIZE_QVGA;
    config.jpeg_quality = 10;
    config.fb_count = 2;
  } else {
    config.frame_size = FRAMESIZE_QVGA;
    config.jpeg_quality = 12;
    config.fb_count = 1;
  }

  esp_err_t err = esp_camera_init(&config);
  if (err != ESP_OK) {
    Serial.printf("Camera init failed with error 0x%x", err);
    return;
  }

  // Connect to Wi-Fi
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("");
  Serial.println("WiFi connected");

  // Configure Secure Client
  client.setInsecure(); // Skip certificate validation for simplicity

  pinMode(LED_GPIO_NUM, OUTPUT);
}

void loop() {
  // Wait for user input or run periodically
  // For this demo, let's wait for a character in Serial Monitor to trigger
  // capture
  Serial.println("Send 'c' to capture and analyze...");
  while (Serial.available() == 0) {
    delay(100);
  }
  while (Serial.available())
    Serial.read(); // Clear buffer

  Serial.println("Capturing image...");
  camera_fb_t *fb = esp_camera_fb_get();
  if (!fb) {
    Serial.println("Camera capture failed");
    return;
  }

  Serial.printf("Image size: %u bytes\n", fb->len);

  // Connect to API
  Serial.println("Connecting to Gemini API...");
  if (client.connect(host, httpsPort)) {
    Serial.println("Connected!");

    // Prepare Base64 Image
    String imageFile = base64::encode(fb->buf, fb->len);

    // Construct JSON Payload
    // We need to be careful with memory. String class in Arduino can fragment
    // heap. But for QVGA, base64 is ~15-20KB. ESP32 has enough RAM.

    String payload =
        "{\"contents\":[{\"parts\":[{\"text\":\"Is there a plastic bottle in "
        "this image? Answer only with '1' for yes or '0' for no. Do not "
        "provide any other "
        "text.\"},{\"inline_data\":{\"mime_type\":\"image/jpeg\",\"data\":\"" +
        imageFile + "\"}}]}]}";

    Serial.println("Sending request...");
    client.println("POST /v1beta/models/gemini-2.0-flash:generateContent?key=" +
                   String(apiKey) + " HTTP/1.1");
    client.println("Host: " + String(host));
    client.println("Content-Type: application/json");
    client.print("Content-Length: ");
    client.println(payload.length());
    client.println();
    client.print(payload);

    // Read Response
    Serial.println("Waiting for response...");
    unsigned long timeout = millis();
    while (client.connected() && millis() - timeout < 10000) {
      if (client.available()) {
        String line = client.readStringUntil('\n');
        // Simple parsing for "text": "1" or "text": "0"
        // This is not robust JSON parsing but works for simple "1" or "0"
        // extraction if formatted standardly Better to look for the specific
        // pattern
        if (line.indexOf("\"text\": \"1\"") >= 0 ||
            line.indexOf("\"text\": \"1\\n\"") >= 0) {
          Serial.println("***************************");
          Serial.println("RESULT: 1 (BOTTLE DETECTED)");
          Serial.println("***************************");
          // Blink LED
          digitalWrite(LED_GPIO_NUM, HIGH);
          delay(1000);
          digitalWrite(LED_GPIO_NUM, LOW);
        } else if (line.indexOf("\"text\": \"0\"") >= 0 ||
                   line.indexOf("\"text\": \"0\\n\"") >= 0) {
          Serial.println("***************************");
          Serial.println("RESULT: 0 (NO BOTTLE)");
          Serial.println("***************************");
        }
        // Debug: print line
        // Serial.println(line);
        timeout = millis(); // Reset timeout on data
      }
    }
    client.stop();
    Serial.println("Connection closed");
  } else {
    Serial.println("Connection failed");
  }

  esp_camera_fb_return(fb);
  delay(2000);
}
