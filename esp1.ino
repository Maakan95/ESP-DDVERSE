/* ESP32 - Capacitive Soil Moisture Sensor
  Simple code to acquire data and log it */

const int MOISTURE_PIN = 35; // ADC1_7, input-only

void setup() {
  Serial.begin(115200);
  delay(100);
  Serial.println("Soil Moisture Sensor Test");
}

void loop() {
  // Read raw ADC value (0–4095 at 12-bit resolution)
  int rawValue = analogRead(MOISTURE_PIN);

  // Map raw value to percentage (calibrate for your sensor!)
  int dry = 3000;   // raw reading in dry air/soil
  int wet = 1200;   // raw reading when probe in water
  int percent = map(rawValue, dry, wet, 0, 100);
  percent = constrain(percent, 0, 100);

  // Print to Serial Monitor
  Serial.print("Raw: ");
  Serial.print(rawValue);
  Serial.print("  Moisture: ");
  Serial.print(percent);
  Serial.println("%");

  delay(2000); // wait 2 seconds before next reading
}

