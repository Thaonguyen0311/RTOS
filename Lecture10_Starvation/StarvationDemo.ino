#include <Arduino.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_timer.h"

static volatile uint32_t lowPriorityCount = 0;
static constexpr int64_t BUSY_WINDOW_US = 1500000;

void lowPriorityTask(void *parameter) {
  (void)parameter;
  for (;;) {
    ++lowPriorityCount;
    // Keep this task Ready whenever the high-priority task is blocked.
    vTaskDelay(1);
  }
}

void highPriorityTask(void *parameter) {
  (void)parameter;
  for (;;) {
    // Recovery window: allows low-priority and idle tasks to execute.
    vTaskDelay(pdMS_TO_TICKS(100));

    const uint32_t before = lowPriorityCount;
    const int64_t start = esp_timer_get_time();

    // Intentionally CPU-bound for a bounded, short interval.
    while ((esp_timer_get_time() - start) < BUSY_WINDOW_US) {
      // No blocking/yield in this loop: the lower-priority task cannot run.
    }

    const uint32_t after = lowPriorityCount;
    Serial.printf("Low-priority count during 1.5 s high-priority burst: %lu (delta=%lu)\n",
                  static_cast<unsigned long>(after),
                  static_cast<unsigned long>(after - before));
  }
}

void setup() {
  Serial.begin(115200);
  vTaskDelay(pdMS_TO_TICKS(500));
  Serial.println("Starvation demo: both tasks pinned to Core 0");

  if (xTaskCreatePinnedToCore(lowPriorityTask, "LowPriority", 2048,
                              nullptr, 1, nullptr, 0) != pdPASS ||
      xTaskCreatePinnedToCore(highPriorityTask, "HighPriority", 3072,
                              nullptr, 3, nullptr, 0) != pdPASS) {
    Serial.println("ERROR: task creation failed");
  }
}

void loop() {
  vTaskDelay(portMAX_DELAY);
}
