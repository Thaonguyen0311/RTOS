#include <Arduino.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include <math.h>

struct SensorSample {
  uint32_t sequence;
  uint32_t timestampMs;
  float value;
};

static QueueHandle_t sampleQueue;
static uint32_t droppedSamples = 0;
static portMUX_TYPE statsMux = portMUX_INITIALIZER_UNLOCKED;

uint32_t getDroppedSamples() {
  uint32_t value;
  portENTER_CRITICAL(&statsMux);
  value = droppedSamples;
  portEXIT_CRITICAL(&statsMux);
  return value;
}

void acquisitionTask(void *parameter) {
  (void)parameter;
  uint32_t sequence = 0;
  TickType_t lastWake = xTaskGetTickCount();

  for (;;) {
    SensorSample sample;
    sample.sequence = sequence++;
    sample.timestampMs = millis();
    sample.value = 25.0f + 5.0f * sinf(static_cast<float>(sample.sequence) * 0.1f);

    if (xQueueSend(sampleQueue, &sample, 0) != pdPASS) {
      portENTER_CRITICAL(&statsMux);
      ++droppedSamples;
      portEXIT_CRITICAL(&statsMux);
    }
    vTaskDelayUntil(&lastWake, pdMS_TO_TICKS(100));
  }
}

void processingTask(void *parameter) {
  (void)parameter;
  SensorSample sample{};
  float runningAverage = 0.0f;
  uint32_t processed = 0;

  for (;;) {
    if (xQueueReceive(sampleQueue, &sample, portMAX_DELAY) == pdTRUE) {
      ++processed;
      runningAverage += (sample.value - runningAverage) / static_cast<float>(processed);
      Serial.printf("Processed #%lu value=%.2f avg=%.2f core=%d dropped=%lu\n",
                    static_cast<unsigned long>(sample.sequence),
                    sample.value,
                    runningAverage,
                    xPortGetCoreID(),
                    static_cast<unsigned long>(getDroppedSamples()));
    }
  }
}

void setup() {
  Serial.begin(115200);
  vTaskDelay(pdMS_TO_TICKS(500));

  if (xPortGetCoreID() < 0) {
    Serial.println("Invalid CPU core");
    return;
  }

  sampleQueue = xQueueCreate(8, sizeof(SensorSample));
  if (sampleQueue == nullptr) {
    Serial.println("ERROR: sample queue creation failed");
    return;
  }

  if (xTaskCreatePinnedToCore(acquisitionTask, "Acquire", 3072, nullptr, 2,
                              nullptr, 0) != pdPASS ||
      xTaskCreatePinnedToCore(processingTask, "Process", 4096, nullptr, 2,
                              nullptr, 1) != pdPASS) {
    Serial.println("ERROR: task creation failed");
    return;
  }

  Serial.println("Dual-core acquisition (Core 0) and processing (Core 1) started.");
}

void loop() {
  vTaskDelay(portMAX_DELAY);
}
