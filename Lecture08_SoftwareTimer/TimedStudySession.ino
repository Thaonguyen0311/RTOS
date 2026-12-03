#include <Arduino.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/timers.h"
#include "freertos/queue.h"

static constexpr uint32_t STUDY_DURATION_SECONDS = 25 * 60;

enum EventType : uint8_t { TIMER_TICK, TIMER_RESET };
struct TimerEvent { EventType type; };

static QueueHandle_t timerEvents;
static TimerHandle_t studyTimer;

void studyTimerCallback(TimerHandle_t timer) {
  (void)timer;
  const TimerEvent event{TIMER_TICK};
  // Timer callbacks must not block. Drop a tick if the queue is full.
  (void)xQueueSend(timerEvents, &event, 0);
}

void commandTask(void *parameter) {
  (void)parameter;
  String command;

  for (;;) {
    while (Serial.available() > 0) {
      const char c = static_cast<char>(Serial.read());
      if (c == '\\n' || c == '\\r') {
        command.trim();
        if (command.equalsIgnoreCase("start")) {
          if (xTimerStart(studyTimer, 0) == pdPASS)
            Serial.println("Study timer started.");
        } else if (command.equalsIgnoreCase("pause")) {
          if (xTimerStop(studyTimer, 0) == pdPASS)
            Serial.println("Study timer paused.");
        } else if (command.equalsIgnoreCase("reset")) {
          const TimerEvent event{TIMER_RESET};
          (void)xQueueSend(timerEvents, &event, 0);
          Serial.println("Reset requested.");
        } else if (command.length() > 0) {
          Serial.println("Commands: start, pause, reset");
        }
        command = "";
      } else if (command.length() < 32) {
        command += c;
      }
    }
    vTaskDelay(pdMS_TO_TICKS(20));
  }
}

void sessionTask(void *parameter) {
  (void)parameter;
  uint32_t elapsedSeconds = 0;
  TimerEvent event{};

  for (;;) {
    if (xQueueReceive(timerEvents, &event, portMAX_DELAY) == pdTRUE) {
      if (event.type == TIMER_RESET) {
        elapsedSeconds = 0;
        Serial.println("Elapsed time: 00:00");
        continue;
      }

      if (elapsedSeconds < STUDY_DURATION_SECONDS) {
        ++elapsedSeconds;
        Serial.printf("Study time: %02lu:%02lu\\n",
                      static_cast<unsigned long>(elapsedSeconds / 60),
                      static_cast<unsigned long>(elapsedSeconds % 60));
      }

      if (elapsedSeconds >= STUDY_DURATION_SECONDS) {
        (void)xTimerStop(studyTimer, 0);
        Serial.println("Study session complete. Take a break!");
      }
    }
  }
}

void setup() {
  Serial.begin(115200);
  vTaskDelay(pdMS_TO_TICKS(500));
  Serial.println("Timed Study Session");
  Serial.println("Type: start | pause | reset");

  timerEvents = xQueueCreate(8, sizeof(TimerEvent));
  if (timerEvents == nullptr) {
    Serial.println("ERROR: event queue creation failed");
    return;
  }

  studyTimer = xTimerCreate(
      "StudyTimer", pdMS_TO_TICKS(1000), pdTRUE, nullptr,
      studyTimerCallback);
  if (studyTimer == nullptr) {
    Serial.println("ERROR: software timer creation failed");
    return;
  }

  if (xTaskCreate(commandTask, "CommandTask", 3072, nullptr, 2, nullptr) != pdPASS ||
      xTaskCreate(sessionTask, "SessionTask", 3072, nullptr, 1, nullptr) != pdPASS) {
    Serial.println("ERROR: task creation failed");
  }
}

void loop() {
  vTaskDelay(portMAX_DELAY);
}
