#include <Arduino.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"

static constexpr size_t BUFFER_SIZE = 5;
static int buffer[BUFFER_SIZE];
static size_t writeIndex = 0;
static size_t readIndex = 0;
static int nextSample = 1;

static SemaphoreHandle_t emptySlots;
static SemaphoreHandle_t filledSlots;
static SemaphoreHandle_t bufferMutex;

void producerTask(void *arg) {
  (void)arg;
  for (;;) {
    const int value = nextSample++;

    if (xSemaphoreTake(emptySlots, portMAX_DELAY) == pdTRUE) {
      xSemaphoreTake(bufferMutex, portMAX_DELAY);
      buffer[writeIndex] = value;
      writeIndex = (writeIndex + 1) % BUFFER_SIZE;
      xSemaphoreGive(bufferMutex);

      xSemaphoreGive(filledSlots);
      Serial.printf("Produced: %d\n", value);
    }
    vTaskDelay(pdMS_TO_TICKS(500));
  }
}

void consumerTask(void *arg) {
  (void)arg;
  for (;;) {
    if (xSemaphoreTake(filledSlots, portMAX_DELAY) == pdTRUE) {
      int value;
      xSemaphoreTake(bufferMutex, portMAX_DELAY);
      value = buffer[readIndex];
      readIndex = (readIndex + 1) % BUFFER_SIZE;
      xSemaphoreGive(bufferMutex);

      xSemaphoreGive(emptySlots);
      Serial.printf("Consumed: %d\n", value);
    }
    vTaskDelay(pdMS_TO_TICKS(800));
  }
}

void setup() {
  Serial.begin(115200);
  vTaskDelay(pdMS_TO_TICKS(500));

  emptySlots = xSemaphoreCreateCounting(BUFFER_SIZE, BUFFER_SIZE);
  filledSlots = xSemaphoreCreateCounting(BUFFER_SIZE, 0);
  bufferMutex = xSemaphoreCreateMutex();

  if (emptySlots == nullptr || filledSlots == nullptr || bufferMutex == nullptr) {
    Serial.println("ERROR: semaphore or mutex creation failed");
    return;
  }

  if (xTaskCreate(producerTask, "Producer", 2048, nullptr, 2, nullptr) != pdPASS ||
      xTaskCreate(consumerTask, "Consumer", 2048, nullptr, 1, nullptr) != pdPASS) {
    Serial.println("ERROR: task creation failed");
  }
}

void loop() {
  vTaskDelay(portMAX_DELAY);
}
