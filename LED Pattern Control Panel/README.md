# LED Pattern Control Panel

A small real-time LED controller built with **FreeRTOS on the ESP32-S3**. The project demonstrates how to split input handling and actuator control into independent tasks, then exchange data safely using FreeRTOS queues.

The user can select between three LED patterns, start or stop the animation with a push button, and adjust its speed with a potentiometer.

## Demo

Watch the LED Pattern Control Panel running on the ESP32-S3:

<video src="logs/LED_Pattern_Control.mp4" controls width="100%">
  Your browser does not support embedded videos. [Watch the demo](logs/LED_Pattern_Control.mp4).
</video>

## Features

- **Three LED patterns:** running light, alternating LEDs, and all-LED blinking.
- **Short button press:** select the next pattern.
- **Long button press (700 ms or longer):** start or stop the animation.
- **Potentiometer speed control:** adjusts the pattern interval from approximately **1000 ms (slow)** to **100 ms (fast)**.
- **FreeRTOS task separation:** input sampling and LED control run in separate tasks.
- **Queue-based communication:** button commands and speed updates are passed from the input task to the LED task.

## Architecture

The application uses two FreeRTOS tasks:

| Task | Priority | Responsibility |
|---|---:|---|
| `Task_Input` | 3 | Debounces the push button, detects short/long presses, samples the potentiometer, and sends updates to queues |
| `Task_LED` | 2 | Processes commands, maintains the current pattern/run state, and updates the LED GPIOs |

The input task does not control the LEDs directly. It sends messages to the LED task, which is the **single owner of the LED outputs**.

![FreeRTOS system architecture](docs/architecture.svg)

### Queue communication

| Queue | Length | Data | Purpose |
|---|---:|---|---|
| `commandQueue` | 8 | `CommandType` | Transfers `NEXT_PATTERN` and `TOGGLE_RUN` commands |
| `speedQueue` | 1 | `int` | Transfers the latest LED interval in milliseconds |

The command queue uses non-blocking `xQueueSend(..., 0)`. The speed queue uses `xQueueOverwrite()`, which is appropriate for this one-element queue: a newer speed setting replaces an older setting that has not yet been consumed.

![Input processing and queue message flow](docs/input-flow.svg)

## Hardware

### Main components

- ESP32-S3-DevKitC-1 (WROOM-2 module with octal flash and PSRAM)
- 3 individual LEDs
- 3 current-limiting resistors (typically 220–330 Ω; select a value appropriate for the LEDs)
- 1 momentary push button
- 1 potentiometer (for example, 10 kΩ)
- Breadboard and jumper wires

### Pin assignment

| Component | ESP32-S3 GPIO | Configuration |
|---|---:|---|
| LED 1 | GPIO 5 | Output |
| LED 2 | GPIO 6 | Output |
| LED 3 | GPIO 7 | Output |
| Push button | GPIO 15 | Input with internal pull-up |
| Potentiometer wiper | GPIO 4 | Analog input |

### Wiring notes

- Connect each LED in series with its own current-limiting resistor between its GPIO output and GND (observe LED polarity).
- Connect the push button between **GPIO 15 and GND**. The firmware configures `INPUT_PULLUP`, so a pressed button reads LOW.
- Connect the potentiometer's outer terminals to **3.3 V and GND**, and its wiper (middle terminal) to **GPIO 4**.
- Make sure all components share a common GND. Do not apply 5 V to an ESP32-S3 GPIO or ADC input.

## Button and speed behavior

### Button

The input task checks the button in a loop and applies a **30 ms debounce interval** before accepting a state change.

- A press followed by a release before the long-press threshold sends `NEXT_PATTERN`.
- Holding the button for **700 ms or more** sends `TOGGLE_RUN` once. Releasing after the long press does not also send a pattern-change command.
- The button is checked as part of the input task's 10 ms loop.

The controller starts with pattern index 0 selected and the LEDs stopped. A short press advances the selection; a long press toggles the animation.

### Potentiometer

The ADC is configured for 12-bit readings (0–4095). The input task samples it every 50 ms and maps the reading to a delay interval:

- ADC near 0 → approximately 1000 ms
- ADC near 4095 → approximately 100 ms

A speed update is sent only when the mapped interval differs from the previously sent value by at least 10 ms. This reduces unnecessary queue updates.

## LED patterns

| Pattern index | Name | Behavior |
|---:|---|---|
| 0 | Running light | One LED turns on at a time, moving through LED 1 → LED 2 → LED 3 |
| 1 | Alternating | LED 1 and LED 3 turn on together, then LED 2 turns on |
| 2 | Blink all | All three LEDs turn on and off together |

The selected pattern advances cyclically: **0 → 1 → 2 → 0**. The potentiometer controls the interval between pattern steps.

## Software and project configuration

- **Framework:** Arduino
- **Build system:** PlatformIO
- **Platform:** `espressif32@7.0.1`
- **Board:** `esp32-s3-devkitc-1`
- **RTOS:** FreeRTOS provided by the ESP32 Arduino core

The PlatformIO configuration pins the Espressif platform version to keep the project aligned with the course environment. It also selects octal flash/PSRAM mode:

```ini
platform = espressif32@7.0.1
board = esp32-s3-devkitc-1
framework = arduino
board_build.flash_mode = opi
board_build.arduino.memory_type = opi_opi
```

The build flags enable PSRAM support and select the UART serial path (`ARDUINO_USB_CDC_ON_BOOT=0`).

## Getting started

1. Install **Visual Studio Code** and the **PlatformIO IDE** extension.
2. Clone the repository:

   ```bash
   git clone https://github.com/Thaonguyen0311/RTOS.git
   ```

3. Open the `LED Pattern Control Panel` folder in VS Code as the PlatformIO project.
4. Connect the ESP32-S3 board using the USB-C connector marked **UART**.
5. Build the firmware:

   ```bash
   pio run
   ```

6. Upload it to the board:

   ```bash
   pio run -t upload
   ```

7. Open the serial monitor at **115200 baud**:

   ```bash
   pio device monitor
   ```

The firmware prints a startup message and status updates when the pattern, run state, or speed interval changes.

## Project structure

```text
LED Pattern Control Panel/
├── docs/
│   ├── architecture.svg
│   └── input-flow.svg
├── logs/
│   ├── LED_Pattern_Control.mp4
│   └── device-monitor-261128-202302.log
├── src/
│   └── main.cpp
├── platformio.ini
└── README.md
```

## FreeRTOS concepts demonstrated

- Creating independent tasks with `xTaskCreate()`
- Task priorities and cooperative blocking with `vTaskDelay()`
- Queue creation and message passing with `xQueueCreate()`, `xQueueSend()`, `xQueueReceive()`, and `xQueueOverwrite()`
- Non-blocking queue operations
- Periodic input sampling and software button debouncing
- Separation of input processing from output control

## Notes

- The task priorities are relative: `Task_Input` has priority 3 and `Task_LED` has priority 2.
- The LED task checks for queued messages frequently and updates the pattern when its configured interval elapses.
- If the command queue is full, the current non-blocking send can fail; the firmware does not currently retry or report that dropped command.
- The current implementation uses three discrete LEDs. It does not use the onboard RGB LED.

## License

No license is currently specified for this project. Add a `LICENSE` file if you intend to publish explicit reuse and distribution terms.
