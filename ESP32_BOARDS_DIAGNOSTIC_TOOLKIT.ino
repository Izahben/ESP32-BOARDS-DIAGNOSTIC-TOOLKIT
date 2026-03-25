// ESP32-BOARDS Diagnostic Toolkit
// Author: Izahben
// Tests: CPU, Flash, PSRAM, GPIO, ADC, I2C, WiFi
#include <WiFi.h>
#include <Wire.h>
#include "esp_system.h"
#include "esp_psram.h"

#define TEST_PIN 48      // Change if your board has no LED
#define ADC_PIN 1       // Any ADC-capable pin

void setup() {
  Serial.begin(115200);
  delay(1500);

  Serial.println("\n===== ESP32-S3 DIAGNOSTIC TEST =====");

  // ---------------- CPU / CHIP INFO ----------------
  Serial.print("Chip model: ");
  Serial.println(ESP.getChipModel());

  Serial.print("Chip revision: ");
  Serial.println(ESP.getChipRevision());

  Serial.print("CPU frequency (MHz): ");
  Serial.println(ESP.getCpuFreqMHz());

  // ---------------- FLASH ----------------
  Serial.print("Flash size (MB): ");
  Serial.println(ESP.getFlashChipSize() / (1024 * 1024));

  // ---------------- PSRAM ----------------
  Serial.print("PSRAM detected: ");
  Serial.println(psramFound() ? "YES" : "NO");

  if (psramFound()) {
    Serial.print("PSRAM size (MB): ");
    Serial.println(ESP.getPsramSize() / (1024 * 1024));

    void* test = ps_malloc(1024 * 1024);
    Serial.println(test ? "PSRAM allocation OK" : "PSRAM allocation FAILED");
    if (test) free(test);
  }

  // ---------------- GPIO TEST ----------------
  pinMode(TEST_PIN, OUTPUT);
  Serial.println("Toggling GPIO pin...");

  for (int i = 0; i < 5; i++) {
    digitalWrite(TEST_PIN, HIGH);
    delay(300);
    digitalWrite(TEST_PIN, LOW);
    delay(300);
  }
  Serial.println("GPIO test DONE");

  // ---------------- ADC TEST ----------------
  int adcValue = analogRead(ADC_PIN);
  Serial.print("ADC reading: ");
  Serial.println(adcValue);

  // ---------------- I2C SCAN ----------------
  Wire.begin(5, 6);
  Serial.println("Scanning I2C bus...");

  byte count = 0;
  for (byte i = 1; i < 127; i++) {
    Wire.beginTransmission(i);
    if (Wire.endTransmission() == 0) {
      Serial.print("I2C device found at 0x");
      Serial.println(i, HEX);
      count++;
    }
  }
  Serial.print("I2C scan complete, devices found: ");
  Serial.println(count);

  // ---------------- WIFI TEST ----------------
  Serial.println("Scanning WiFi networks...");
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  delay(500);

  int n = WiFi.scanNetworks();
  Serial.print("Networks found: ");
  Serial.println(n);

  for (int i = 0; i < n; i++) {
    Serial.print(" - ");
    Serial.println(WiFi.SSID(i));
  }

  Serial.println("===== DIAGNOSTIC COMPLETE =====");
}

void loop() {}