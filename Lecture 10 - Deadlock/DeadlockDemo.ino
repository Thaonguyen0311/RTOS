#include <Arduino.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include "freertos/event_groups.h"

static SemaphoreHandle_t mutexA;
static SemaphoreHandle_t mutexB;
static EventGroupHandle_t barrier;

static constexpr EventBits_t TASK_A_HAS_A = BIT0;
static constexpr EventBits_t TASK_B_HAS_B = BIT1;
static constexpr TickType_t LOCK_TIMEOUT = pdMS_TO_TICKS(1500);

void taskA(void *parameter) {
  (void)parameter;
  Serial.println("Task A: requesting mutex A");
  xSemaphoreTake(mutexA, portMAX_DELAY);
  Serial.println("Task A: owns A");

  xEventGroupSetBits(barrier, TASK_A_HAS_A);
  xEventGroupWaitBits(barrier, TASK_A_HAS_A | TASK_B_HAS_B,
                      pdFALSE, pdTRUE, portMAX_DELAY);

  Serial.println("Task A: requesting mutex B (held by Task B)");
  if (xSemaphoreTake(mutexB, LOCK_TIMEOUT) == pdTRUE) {
    Serial.println("Task A: acquired B after recovery");
    xSemaphoreGive(mutexB);
  } else {
    Serial.println("Task A: timeout — circular wait detected");
  }

  xSemaphoreGive(mutexA);
  Serial.println("Task A: released A");
  vTaskDelete(nullptr);
}

void taskB(void *parameter) {
  (void)parameter;
  Serial.println("Task B: requesting mutex B");
  xSemaphoreTake(mutexB, portMAX_DELAY);
  Serial.println("Task B: owns B");

  xEventGroupSetBits(barrier, TASK_B_HAS_B);
  xEventGroupWaitBits(barrier, TASK_A_HAS_A | TASK_B_HAS_B,
                      pdFALSE, pdTRUE, portMAX_DELAY);

  Serial.println("Task B: requesting mutex A (held by Task A)");
  if (xSemaphoreTake(mutexA, LOCK_TIMEOUT) == pdTRUE) {
    Serial.println("Task B: acquired A after recovery");
    xSemaphoreGive(mutexA);
  } else {
    Serial.println("Task B: timeout — circular wait detected");
  }

  xSemaphoreGive(mutexB);
  Serial.println("Task B: released B");
  vTaskDelete(nullptr);
}

void setup() {
  Serial.begin(115200);
  vTaskDelay(pdMS_TO_TICKS(500));

  mutexA = xSemaphoreCreateMutex();
  mutexB = xSemaphoreCreateMutex();
  barrier = xEventGroupCreate();

  if (mutexA == nullptr || mutexB == nullptr || barrier == nullptr) {
    Serial.println("ERROR: synchronization object creation failed");
    return;
  }

  Serial.println("Deadlock demo: opposite lock ordering, bounded recovery");
  if (xTaskCreatePinnedToCore(taskA, "TaskA", 3072, nullptr, 2, nullptr, 0) != pdPASS ||
      xTaskCreatePinnedToCore(taskB, "TaskB", 3072, nullptr, 2, nullptr, 0) != pdPASS) {
    Serial.println("ERROR: task creation failed");
  }
}

void loop() {
  vTaskDelay(portMAX_DELAY);
}
