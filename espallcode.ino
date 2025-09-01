//Complete code for Portable Multi-Sensor Embedded System

#include "esp_sleep.h"

const int MOISTURE_PIN = 35;        // Sensor output pin (ADC1_7, input only)
const uint64_t uS_TO_S_FACTOR = 1000000ULL;  
const uint64_t TIME_TO_SLEEP = 600; // Sleep time in seconds (600 = 10 minutes)

// Calibration values (adjust for your sensor/soil)
const int DRY_VALUE = 3000;   // raw reading in dry air/soil
const int WET_VALUE = 1200;   // raw reading in water

void setup() {
  Serial.begin(115200);
  delay(100);

  Serial.println("=== Soil Moisture Measurement ===");

  // Take raw reading
  int raw = analogRead(MOISTURE_PIN);

  // Convert to percentage
  int percent = map(raw, DRY_VALUE, WET_VALUE, 0, 100);
  percent = constrain(percent, 0, 100);

  // Print to Serial
  Serial.print("Raw: ");
  Serial.print(raw);
  Serial.print("  Moisture: ");
  Serial.print(percent);
  Serial.println("%");

  // Configure deep sleep
  esp_sleep_enable_timer_wakeup(TIME_TO_SLEEP * uS_TO_S_FACTOR);
  Serial.printf("Sleeping for %llu seconds...\n", TIME_TO_SLEEP);
  delay(100);

  // Enter deep sleep
  esp_deep_sleep_start();
}

void loop() {
  // not used; ESP32 restarts in setup() after waking
}
