#include <Arduino.h>
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"

static constexpr uint32_t TIMER_PERIOD_US = 1000000;
static constexpr UBaseType_t EVENT_QUEUE_LENGTH = 10;

struct TimerEvent {
  uint32_t sequence;
  uint32_t timestampUs;
};

static QueueHandle_t eventQueue;
static hw_timer_t *hardwareTimer = nullptr;
static volatile uint32_t interruptSequence = 0;
static volatile uint32_t droppedEvents = 0;

void ARDUINO_ISR_ATTR onHardwareTimer() {
  BaseType_t higherPriorityTaskWoken = pdFALSE;
  TimerEvent event;
  event.sequence = ++interruptSequence;
  event.timestampUs = static_cast<uint32_t>(esp_timer_get_time());

  if (xQueueSendFromISR(eventQueue, &event, &higherPriorityTaskWoken) != pdPASS) {
    ++droppedEvents;
  }
  if (higherPriorityTaskWoken == pdTRUE) {
    portYIELD_FROM_ISR();
  }
}

void eventConsumerTask(void *parameter) {
  (void)parameter;
  TimerEvent event{};

  for (;;) {
    if (xQueueReceive(eventQueue, &event, portMAX_DELAY) == pdTRUE) {
      Serial.printf("Timer event #%lu at %lu us | dropped=%lu\\n",
                    static_cast<unsigned long>(event.sequence),
                    static_cast<unsigned long>(event.timestampUs),
                    static_cast<unsigned long>(droppedEvents));
    }
  }
}

void setup() {
  Serial.begin(115200);
  vTaskDelay(pdMS_TO_TICKS(500));

  eventQueue = xQueueCreate(EVENT_QUEUE_LENGTH, sizeof(TimerEvent));
  if (eventQueue == nullptr) {
    Serial.println("ERROR: queue creation failed");
    return;
  }

  if (xTaskCreate(eventConsumerTask, "EventConsumer", 3072, nullptr, 3, nullptr) != pdPASS) {
    Serial.println("ERROR: consumer task creation failed");
    return;
  }

  // ESP32 Arduino core 3.x: timerBegin() takes frequency in Hz.
  hardwareTimer = timerBegin(1000000);
  if (hardwareTimer == nullptr) {
    Serial.println("ERROR: hardware timer creation failed");
    return;
  }

  timerAttachInterrupt(hardwareTimer, &onHardwareTimer);
  timerAlarm(hardwareTimer, TIMER_PERIOD_US, true, 0);
  Serial.println("1-second hardware timer started.");
}

void loop() {
  vTaskDelay(portMAX_DELAY);
}
