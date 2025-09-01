#include "esp_sleep.h"

const int MOISTURE_PIN = 35;    // Sensor output pin
const uint64_t uS_TO_S_FACTOR = 1000000ULL;  
const uint64_t TIME_TO_SLEEP = 600; // 600s = 10 minutes

void setup() {
  Serial.begin(115200);
  delay(100);

  // Take a reading
  int raw = analogRead(MOISTURE_PIN);

  Serial.print("Moisture raw: ");
  Serial.println(raw);

  // Configure timer wake-up
  esp_sleep_enable_timer_wakeup(TIME_TO_SLEEP * uS_TO_S_FACTOR);

  Serial.println("Going to deep sleep now...");
  delay(100);

  esp_deep_sleep_start(); // Sleep forever until wake-up event
}
void loop() {
  // not used; device resets into setup() after wake
}
