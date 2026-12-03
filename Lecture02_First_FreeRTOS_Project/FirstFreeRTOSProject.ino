#include <Arduino.h>

static constexpr TickType_t FAST_PERIOD = pdMS_TO_TICKS(500);
static constexpr TickType_t SLOW_PERIOD = pdMS_TO_TICKS(1000);

void fastTask(void *parameter) {
  (void)parameter;
  TickType_t lastWake = xTaskGetTickCount();

  for (;;) {
    Serial.printf("[FAST] tick=%lu core=%d\\n",
                  static_cast<unsigned long>(xTaskGetTickCount()),
                  xPortGetCoreID());
    vTaskDelayUntil(&lastWake, FAST_PERIOD);
  }
}

void slowTask(void *parameter) {
  (void)parameter;
  TickType_t lastWake = xTaskGetTickCount();

  for (;;) {
    Serial.printf("[SLOW] tick=%lu core=%d\\n",
                  static_cast<unsigned long>(xTaskGetTickCount()),
                  xPortGetCoreID());
    vTaskDelayUntil(&lastWake, SLOW_PERIOD);
  }
}

void setup() {
  Serial.begin(115200);
  vTaskDelay(pdMS_TO_TICKS(500));
  Serial.println("Lecture 2 - First FreeRTOS Project");

  BaseType_t fastResult = xTaskCreatePinnedToCore(
      fastTask, "FastTask", 2048, nullptr, 2, nullptr, 0);
  BaseType_t slowResult = xTaskCreatePinnedToCore(
      slowTask, "SlowTask", 2048, nullptr, 1, nullptr, 0);

  if (fastResult != pdPASS || slowResult != pdPASS) {
    Serial.println("ERROR: task creation failed");
  }
}

void loop() {
  vTaskDelay(portMAX_DELAY);
}
