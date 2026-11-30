
#include <Arduino.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"

// ========================================
// 1. HARDWARE CONFIGURATION
// ========================================

#define LED1 5
#define LED2 6
#define LED3 7

#define BUTTON_PIN 15
#define POT_PIN 4

const int ledPins[] = {LED1, LED2, LED3};
const int NUM_LEDS = 3;

// ========================================
// 2. COMMAND DEFINITIONS
// ========================================

enum CommandType {
    NEXT_PATTERN,
    TOGGLE_RUN
};

// ========================================
// 3. QUEUES
// ========================================

QueueHandle_t commandQueue;
QueueHandle_t speedQueue;

// ========================================
// 4. TASK DECLARATIONS
// ========================================

void Task_Input(void *parameter);
void Task_LED(void *parameter);

// ========================================
// 5. LED HELPER FUNCTIONS
// ========================================

void allLEDsOff() {

    for (int i = 0; i < NUM_LEDS; i++) {
        digitalWrite(ledPins[i], LOW);
    }
}

void updatePattern(int pattern, int step) {

    allLEDsOff();

    switch (pattern) {

        // Pattern 1: Running Light
        case 0:

            digitalWrite(
                ledPins[step % NUM_LEDS],
                HIGH
            );

            break;

        // Pattern 2: Alternating
        case 1:

            if (step % 2 == 0) {
                digitalWrite(LED1, HIGH);
                digitalWrite(LED3, HIGH);
            }
            else {
                digitalWrite(LED2, HIGH);
            }

            break;

        // Pattern 3: Blink All
        case 2:

            if (step % 2 == 0) {
                for (int i = 0; i < NUM_LEDS; i++) {
                    digitalWrite(ledPins[i], HIGH);
                }
            }

            break;
    }
}

// ========================================
// 6. INPUT TASK
// ========================================

void Task_Input(void *parameter) {

    // Button debounce
    bool lastReading = HIGH;
    bool stableState = HIGH;

    unsigned long lastDebounceTime = 0;
    unsigned long pressStartTime = 0;

    bool longPressHandled = false;

    // Potentiometer
    int lastSpeed = -1;

    unsigned long lastPotRead = 0;

    while (true) {

        unsigned long now = millis();

        // --------------------------------
        // A. READ BUTTON
        // --------------------------------

        bool reading = digitalRead(BUTTON_PIN);

        if (reading != lastReading) {
            lastDebounceTime = now;
            lastReading = reading;
        }

        // Debounce: 30 ms
        if (now - lastDebounceTime >= 30) {

            if (reading != stableState) {

                bool previousState = stableState;
                stableState = reading;

                // Button pressed
                if (previousState == HIGH &&
                    stableState == LOW) {

                    pressStartTime = now;
                    longPressHandled = false;
                }

                // Button released
                if (previousState == LOW &&
                    stableState == HIGH) {

                    // Short press
                    if (!longPressHandled) {

                        CommandType cmd = NEXT_PATTERN;

                        xQueueSend(
                            commandQueue,
                            &cmd,
                            0
                        );
                    }
                }
            }
        }

        // --------------------------------
        // B. DETECT LONG PRESS
        // --------------------------------

        if (stableState == LOW &&
            !longPressHandled &&
            now - pressStartTime >= 700) {

            CommandType cmd = TOGGLE_RUN;

            xQueueSend(
                commandQueue,
                &cmd,
                0
            );

            longPressHandled = true;
        }

        // --------------------------------
        // C. READ POTENTIOMETER
        // --------------------------------

        if (now - lastPotRead >= 50) {

            lastPotRead = now;

            int potValue = analogRead(POT_PIN);

            // Map ADC to LED interval
            // 1000 ms = slow
            // 100 ms  = fast

            int speed = map(
                potValue,
                0,
                4095,
                1000,
                100
            );

            // Update only when value changes
            // significantly

            if (lastSpeed < 0 ||
                abs(speed - lastSpeed) >= 10) {

                xQueueOverwrite(
                    speedQueue,
                    &speed
                );

                lastSpeed = speed;
            }
        }

        vTaskDelay(pdMS_TO_TICKS(10));
    }
}

// ========================================
// 7. LED CONTROLLER TASK
// ========================================

void Task_LED(void *parameter) {

    int currentPattern = 0;
    int currentSpeed = 500;

    int step = 0;

    bool isRunning = false;

    unsigned long previousTime = 0;

    CommandType cmd;

    while (true) {

        unsigned long now = millis();

        // --------------------------------
        // A. RECEIVE BUTTON COMMANDS
        // --------------------------------

        while (xQueueReceive(
            commandQueue,
            &cmd,
            0
        ) == pdTRUE) {

            switch (cmd) {

                case NEXT_PATTERN:

                    currentPattern =
                        (currentPattern + 1) % 3;

                    step = 0;

                    Serial.print("Pattern: ");
                    Serial.println(currentPattern + 1);

                    if (isRunning) {
                        updatePattern(currentPattern, step);
                        previousTime = now;
                    }

                    break;

                case TOGGLE_RUN:

                    isRunning = !isRunning;

                    if (isRunning) {

                        step = 0;
                        previousTime = now;

                        updatePattern(
                            currentPattern,
                            step
                        );

                        Serial.println("LED STARTED");
                    }
                    else {

                        allLEDsOff();

                        Serial.println("LED STOPPED");
                    }

                    break;
            }
        }

        // --------------------------------
        // B. RECEIVE SPEED
        // --------------------------------

        int newSpeed;

        if (xQueueReceive(
            speedQueue,
            &newSpeed,
            0
        ) == pdTRUE) {

            currentSpeed = newSpeed;

            Serial.print("Speed interval: ");
            Serial.println(currentSpeed);
        }

        // --------------------------------
        // C. UPDATE LED PATTERN
        // --------------------------------

        if (isRunning) {

            if (now - previousTime >=
                (unsigned long)currentSpeed) {

                previousTime = now;

                step++;

                updatePattern(
                    currentPattern,
                    step
                );
            }
        }

        // Allow other tasks to execute
        vTaskDelay(pdMS_TO_TICKS(5));
    }
}

// ========================================
// 8. SETUP
// ========================================

void setup() {

    Serial.begin(115200);

    // Configure LEDs
    for (int i = 0; i < NUM_LEDS; i++) {
        pinMode(ledPins[i], OUTPUT);
    }

    allLEDsOff();

    // Configure button
    pinMode(BUTTON_PIN, INPUT_PULLUP);

    // Configure ADC
    analogReadResolution(12);

    // Create queues
    commandQueue = xQueueCreate(
        8,
        sizeof(CommandType)
    );

    speedQueue = xQueueCreate(
        1,
        sizeof(int)
    );

    if (commandQueue == NULL ||
        speedQueue == NULL) {

        Serial.println("Queue creation failed!");
        return;
    }

    // Create Input Task
    xTaskCreate(
        Task_Input,
        "Input Task",
        4096,
        NULL,
        3,
        NULL
    );

    // Create LED Task
    xTaskCreate(
        Task_LED,
        "LED Task",
        4096,
        NULL,
        2,
        NULL
    );

    Serial.println("LED Control Panel Ready");
}

// ========================================
// 9. LOOP
// ========================================

void loop() {

    // FreeRTOS handles the main tasks

    vTaskDelay(pdMS_TO_TICKS(1000));
}
