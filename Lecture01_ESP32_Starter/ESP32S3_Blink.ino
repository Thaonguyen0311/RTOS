#include <Arduino.h>

constexpr uint8_t LED_PIN = 2;  // Change to the pin required by your board/lab.

void setup() {
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(115200);
  delay(500);
  Serial.println("ESP32-S3 is ready");
}

void loop() {
  static uint32_t counter = 0;
  digitalWrite(LED_PIN, HIGH);
  Serial.printf("LED ON | counter=%lu\n", static_cast<unsigned long>(counter++));
  delay(500);

  digitalWrite(LED_PIN, LOW);
  Serial.println("LED OFF");
  delay(500);
}
