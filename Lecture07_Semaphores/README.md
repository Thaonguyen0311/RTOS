# Lecture 7 — Sharing a Buffer with Semaphores

## Objective
Demonstrate safe sharing of a fixed-size buffer between a producer task and a consumer task using FreeRTOS counting/binary semaphores. The producer waits when the buffer is full; the consumer waits when it is empty.

## Design
- A ring buffer stores integer samples.
- `emptySlots` is a counting semaphore initialized to the buffer capacity.
- `filledSlots` is a counting semaphore initialized to zero.
- `bufferMutex` protects the ring-buffer indices and storage.
- The producer waits for an empty slot, writes one item under the mutex, then signals a filled slot.
- The consumer waits for a filled slot, reads one item under the mutex, then signals an empty slot.

The ordering avoids accessing an item before it has been produced and avoids overwriting an item before it has been consumed.

## ESP32 / Arduino FreeRTOS code

```cpp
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
    int value = nextSample++;

    // Wait until at least one free slot exists.
    if (xSemaphoreTake(emptySlots, portMAX_DELAY) == pdTRUE) {
      xSemaphoreTake(bufferMutex, portMAX_DELAY);
      buffer[writeIndex] = value;
      writeIndex = (writeIndex + 1) % BUFFER_SIZE;
      xSemaphoreGive(bufferMutex);

      // Publish the newly written item.
      xSemaphoreGive(filledSlots);
      Serial.printf("Produced: %d\\n", value);
    }
    vTaskDelay(pdMS_TO_TICKS(500));
  }
}

void consumerTask(void *arg) {
  (void)arg;
  for (;;) {
    // Wait until the producer has published an item.
    if (xSemaphoreTake(filledSlots, portMAX_DELAY) == pdTRUE) {
      int value;
      xSemaphoreTake(bufferMutex, portMAX_DELAY);
      value = buffer[readIndex];
      readIndex = (readIndex + 1) % BUFFER_SIZE;
      xSemaphoreGive(bufferMutex);

      // Release one slot for the next producer write.
      xSemaphoreGive(emptySlots);
      Serial.printf("Consumed: %d\\n", value);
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
    Serial.println("Semaphore/mutex creation failed.");
    while (true) vTaskDelay(pdMS_TO_TICKS(1000));
  }

  if (xTaskCreate(producerTask, "Producer", 2048, nullptr, 2, nullptr) != pdPASS ||
      xTaskCreate(consumerTask, "Consumer", 2048, nullptr, 1, nullptr) != pdPASS) {
    Serial.println("Task creation failed.");
    while (true) vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

void loop() {
  vTaskDelay(portMAX_DELAY);
}
```

## Expected behavior
The Serial Monitor should show produced and consumed values in the same order. Since the producer period (500 ms) is shorter than the consumer period (800 ms), the queue gradually fills. When all five slots are occupied, the producer blocks on `emptySlots`; after the consumer removes an item, the producer can continue. The consumer blocks on `filledSlots` whenever the buffer is empty.

These are expected logical behaviors, not measured hardware results. Run the sketch on the target board and add a real Serial Monitor screenshot before submission.

## Questions and answers
1. **Why are two counting semaphores used?** They track the number of free and occupied buffer slots, preventing overflow and underflow.
2. **Why is a mutex also needed?** The counting semaphores track capacity, while the mutex ensures that shared indices and buffer data are updated atomically.
3. **What happens when the buffer is full?** The producer blocks while waiting for an empty slot; it does not overwrite unread data.
4. **What happens when the buffer is empty?** The consumer blocks while waiting for a filled slot; it does not read invalid data.
5. **Why signal after updating the buffer?** The consumer must not wake up until the item is fully written; likewise the producer must not reuse a slot until the item is read.

## Test checklist
- [ ] Compile and upload to ESP32-S3.
- [ ] Observe increasing produced values.
- [ ] Confirm consumed values preserve FIFO order.
- [ ] Confirm producer blocks when all slots are occupied.
- [ ] Confirm consumer blocks when there are no items.
- [ ] Add actual board screenshot and any observed timing notes.

## Reflection
The experiment separates two concerns: counting semaphores represent resource availability, while a mutex protects the critical section. This is a common producer-consumer synchronization pattern in embedded systems.
