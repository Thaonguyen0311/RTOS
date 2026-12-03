# Project Report — LED Pattern Control Panel

**Course:** Real-Time Systems, Savonia UAS, 2026  
**Platform:** ESP32-S3-DevKitC-1  
**Framework:** Arduino + FreeRTOS  
**Build system:** PlatformIO

## 1. Abstract

The LED Pattern Control Panel is a small embedded controller built on an ESP32-S3. It lets a user select one of three LED patterns, start or stop the animation with a push button, and adjust the animation speed using a potentiometer. The firmware separates input handling from LED control into two FreeRTOS tasks and transfers user commands and speed updates through queues.

The project demonstrates task decomposition, task priorities, queue-based inter-task communication, periodic input sampling, button debouncing, and responsive control of an embedded output.

## 2. Objectives

The project aims to:
- Split user input processing and LED output control into independent FreeRTOS tasks.
- Demonstrate safe communication between tasks using queues.
- Provide three selectable LED animation patterns.
- Use short and long button presses for separate control actions.
- Adjust the animation interval using an analog potentiometer.
- Document the firmware architecture and testing evidence.

## 3. Hardware

| Component | ESP32-S3 connection | Purpose |
|---|---:|---|
| LED 1 | GPIO 5 | Pattern output |
| LED 2 | GPIO 6 | Pattern output |
| LED 3 | GPIO 7 | Pattern output |
| Push button | GPIO 15 to GND | Pattern select / run toggle |
| Potentiometer wiper | GPIO 4 | Speed input |
| Potentiometer outer pins | 3.3 V and GND | Analog input reference |

Each discrete LED uses its own current-limiting resistor (typically 220–330 Ω, selected for the LED and supply). The push button uses INPUT_PULLUP, so a press is read as LOW. All components share a common ground. ESP32 GPIO and ADC inputs must not be driven with 5 V.

## 4. Software architecture

The firmware contains two application tasks.

### 4.1 Input task

Task_Input runs at priority 3. It:
- Samples the push button in a 10 ms loop.
- Applies a 30 ms debounce interval.
- Sends NEXT_PATTERN after a short press.
- Sends TOGGLE_RUN once when a press lasts at least 700 ms.
- Samples the potentiometer every 50 ms.
- Maps the 12-bit ADC reading (0–4095) to an LED interval of approximately 1000 ms (slow) to 100 ms (fast).
- Sends a speed update only when the mapped interval changes by at least 10 ms.

The input task does not write to the LEDs directly. This keeps hardware input handling separate from actuator control.

### 4.2 LED task

Task_LED runs at priority 2. It:
- Receives button commands from commandQueue.
- Receives the latest speed from speedQueue.
- Maintains the selected pattern and run/stop state.
- Updates the LED GPIOs when the configured interval elapses.

The LED task is the single owner of the LED outputs. This avoids two tasks trying to control the same GPIO pins independently.

### 4.3 Queue communication

| Queue | Length | Item | Use |
|---|---:|---|---|
| commandQueue | 8 | CommandType | Pattern selection and start/stop commands |
| speedQueue | 1 | int | Most recent speed interval in milliseconds |

commandQueue uses non-blocking xQueueSend(..., 0). speedQueue uses xQueueOverwrite(), which suits a one-element queue when only the latest speed value matters.

### 4.4 Timing

The input task uses a 10 ms delay between button checks and polls the potentiometer every 50 ms. The LED task checks queued messages and compares elapsed time with the selected speed interval. This keeps input sampling and animation timing independent.

## 5. LED patterns and user interaction

| Pattern | Behavior |
|---|---|
| Running light | One LED turns on at a time: LED 1 → LED 2 → LED 3 |
| Alternating | LED 1 and LED 3 turn on together, followed by LED 2 |
| Blink all | All three LEDs turn on and off together |

The selected pattern advances cyclically: 0 → 1 → 2 → 0. A short press selects the next pattern. A long press (700 ms or longer) toggles the animation. The potentiometer changes the interval between pattern steps.

## 6. Implementation and repository contents

The PlatformIO project is in LED Pattern Control Panel/:
- src/main.cpp — firmware implementation.
- platformio.ini — platform, board, framework, and build configuration.
- docs/architecture.svg — task architecture.
- docs/input-flow.svg — input and queue flow.
- logs/device-monitor-261128-202302.log — captured device serial output.
- logs/LED_Pattern_Control.mp4 — project demonstration recording.

## 7. Testing and evidence

The captured serial log contains the startup message LED Control Panel Ready, a series of speed updates from the potentiometer (including values near 100 ms and 1000 ms), pattern selection messages (Pattern: 1, Pattern: 2, Pattern: 3), and a LED STARTED event.

This evidence shows that the firmware booted, the input task generated speed and pattern events, and the controller received a run command. The demo video in the project folder provides additional visual evidence.

| Test | Evidence in repository | Result to confirm in final board test |
|---|---|---|
| Firmware startup | Device monitor log | Startup message visible |
| Potentiometer speed updates | Device monitor log | Interval responds smoothly across its range |
| Pattern selection | Device monitor log | Pattern index cycles 1–3 |
| Start/stop | Device monitor log | Animation starts and stops on long press |
| LED visual behavior | Demo video | Each of the three patterns appears correctly |
| Button debounce | Firmware implementation | No repeated actions from contact bounce |

No numerical latency or performance benchmark is claimed in this report.

## 8. Limitations and future improvements

The current command queue uses non-blocking sends. If it is full, a button command can be dropped because the firmware does not retry or report that specific failure. A future version could count failed sends and expose the count in diagnostics.

Other possible improvements include:
- Add explicit unit or integration tests for short-press and long-press recognition.
- Record queue high-water marks and dropped-command statistics.
- Add a configuration menu for button threshold and speed range.
- Capture measured timing error against a reference clock.
- Separate hardware-independent pattern logic from ESP32 GPIO operations for easier testing.

## 9. Conclusion

The project uses FreeRTOS to split user input and LED control into independent activities. Queues provide a clear communication boundary between the tasks, while the potentiometer and push button provide real-time control of the animation. The repository includes the firmware, architecture diagrams, serial log, and demonstration video. The project is a practical example of task scheduling and inter-task communication on an ESP32-S3.

## 10. AI/tool usage reflection

AI assistance may be used to review explanations, suggest test cases, and identify possible improvements. The student remains responsible for checking the firmware on the physical board, understanding the scheduling and queue behavior, and being able to explain each engineering decision during the oral demonstration. Add a brief personal note here describing which parts were independently designed, modified, and verified.
