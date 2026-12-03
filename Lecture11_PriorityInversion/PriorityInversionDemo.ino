#include <Arduino.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"

// Set to 1 to use a mutex with priority inheritance.
// Set to 0 to use a binary semaphore without priority inheritance.
#define USE_MUTEX 1

static SemaphoreHandle_t sharedResource;
static SemaphoreHandle_t lowOwnsResource;
static TaskHandle_t lowTaskHandle = nullptr;

void lowPriorityTask(void *parameter) {
  (void)parameter;
  xSemaphoreTake(sharedResource, portMAX_DELAY);
  Serial.println("LOW: acquired shared resource");
  xSemaphoreGive(lowOwnsResource);

  const TickType_t start = xTaskGetTickCount();
  UBaseType_t lastReportedPriority = uxTaskPriorityGet(nullptr);

  // Hold the resource long enough for HIGH to block and MEDIUM to compete.
  while ((xTaskGetTickCount() - start) < pdMS_TO_TICKS(700)) {
    const UBaseType_t currentPriority = uxTaskPriorityGet(nullptr);
    if (currentPriority != lastReportedPriority) {
      Serial.printf("LOW: effective priority changed %u -> %u\n",
                    static_cast<unsigned>(lastReportedPriority),
                    static_cast<unsigned>(currentPriority));
      lastReportedPriority = currentPriority;
    }
    vTaskDelay(pdMS_TO_TICKS(20));
  }

  Serial.println("LOW: releasing shared resource");
  xSemaphoreGive(sharedResource);
  vTaskDelete(nullptr);
}

void mediumPriorityTask(void *parameter) {
  (void)parameter;
  for (;;) {
    // Bounded CPU work; periodic delay also keeps the idle task alive.
    volatile uint32_t work = 0;
    for (uint32_t i = 0; i < 50000; ++i) work += i;
    (void)work;
    vTaskDelay(1);
  }
}

void highPriorityTask(void *parameter) {
  (void)parameter;
  Serial.println("HIGH: requesting the resource held by LOW");
  const TickType_t waitStart = xTaskGetTickCount();
  xSemaphoreTake(sharedResource, portMAX_DELAY);
  const TickType_t waited = xTaskGetTickCount() - waitStart;
  Serial.printf("HIGH: acquired resource after %lu ms\n",
                static_cast<unsigned long>(waited * portTICK_PERIOD_MS));
  xSemaphoreGive(sharedResource);
  vTaskDelete(nullptr);
}

void setup() {
  Serial.begin(115200);
  vTaskDelay(pdMS_TO_TICKS(500));

#if USE_MUTEX
  sharedResource = xSemaphoreCreateMutex();
  Serial.println("Priority inversion demo: FreeRTOS MUTEX (priority inheritance)");
#else
  sharedResource = xSemaphoreCreateBinary();
  if (sharedResource != nullptr) xSemaphoreGive(sharedResource);
  Serial.println("Priority inversion demo: BINARY SEMAPHORE (no priority inheritance)");
#endif

  lowOwnsResource = xSemaphoreCreateBinary();
  if (sharedResource == nullptr || lowOwnsResource == nullptr) {
    Serial.println("ERROR: semaphore creation failed");
    return;
  }

  // Start LOW first and wait until it definitely owns the shared resource.
  if (xTaskCreatePinnedToCore(lowPriorityTask, "LOW", 3072, nullptr, 1,
                              &lowTaskHandle, 0) != pdPASS) {
    Serial.println("ERROR: low task creation failed");
    return;
  }
  xSemaphoreTake(lowOwnsResource, portMAX_DELAY);

  // MEDIUM can now compete; HIGH will block on the resource owned by LOW.
  if (xTaskCreatePinnedToCore(mediumPriorityTask, "MEDIUM", 2048, nullptr, 2,
                              nullptr, 0) != pdPASS ||
      xTaskCreatePinnedToCore(highPriorityTask, "HIGH", 3072, nullptr, 3,
                              nullptr, 0) != pdPASS) {
    Serial.println("ERROR: task creation failed");
  }
}

void loop() {
  vTaskDelay(portMAX_DELAY);
}
