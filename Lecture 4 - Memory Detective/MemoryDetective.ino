#include <Arduino.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"

#ifndef TASK_STACK_BYTES
#define TASK_STACK_BYTES 4096
#endif

static SemaphoreHandle_t taskStarted;

void memoryTask(void *parameter) {
  (void)parameter;
  // Signal that this task has started, then suspend it so its stack remains allocated.
  xSemaphoreGive(taskStarted);
  vTaskSuspend(nullptr);
}

void printHeap(const char *label) {
  Serial.printf("%s: %lu bytes free heap\n",
                label, static_cast<unsigned long>(ESP.getFreeHeap()));
}

void setup() {
  Serial.begin(115200);
  vTaskDelay(pdMS_TO_TICKS(500));

  taskStarted = xSemaphoreCreateCounting(2, 0);
  if (taskStarted == nullptr) {
    Serial.println("ERROR: start semaphore allocation failed");
    return;
  }

  Serial.printf("Memory Detective | task stack=%d bytes\n", TASK_STACK_BYTES);
  printHeap("Before tasks");

  if (xTaskCreatePinnedToCore(memoryTask, "MemoryTaskA", TASK_STACK_BYTES,
                              nullptr, 2, nullptr, 0) != pdPASS) {
    Serial.println("ERROR: Task A creation failed");
    return;
  }
  xSemaphoreTake(taskStarted, portMAX_DELAY);
  printHeap("After Task A");

  if (xTaskCreatePinnedToCore(memoryTask, "MemoryTaskB", TASK_STACK_BYTES,
                              nullptr, 2, nullptr, 0) != pdPASS) {
    Serial.println("ERROR: Task B creation failed");
    return;
  }
  xSemaphoreTake(taskStarted, portMAX_DELAY);
  printHeap("After Task B");

  Serial.println("Measurement finished. Reset the board for another stack-size run.");
}

void loop() {
  vTaskDelay(portMAX_DELAY);
}
