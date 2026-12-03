# Lecture 1 — Getting Started with ESP32-S3 and Arduino IDE

## Goal
Set up the ESP32-S3 development environment, upload a first sketch, and verify serial communication. This is a practical starter record based on the Moodle assignment title; compare the exact pin/wiring requirements with the teacher's assignment sheet before submission.

## Setup checklist
1. Install Arduino IDE 2.x.
2. In Boards Manager, install **esp32 by Espressif Systems**.
3. Connect the ESP32-S3 with a USB data cable.
4. Select the ESP32-S3 board profile (for example, ESP32S3 Dev Module) and the correct serial port.
5. For native USB serial, enable **USB CDC On Boot** when required by the selected board/core.
6. Select the correct upload speed and port, then upload the sketch below.
7. Open Serial Monitor at 115200 baud and verify the counter output.

## First upload sketch

This example uses Serial output and an external LED on GPIO 2. Connect the LED in series with a suitable current-limiting resistor (typically 220–330 Ω) to GND. If the assignment specifies another pin or onboard LED, change `LED_PIN` accordingly.

```cpp
#include <Arduino.h>

constexpr uint8_t LED_PIN = 2;

void setup() {
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(115200);
  delay(500);
  Serial.println("ESP32-S3 is ready");
}

void loop() {
  static uint32_t counter = 0;
  digitalWrite(LED_PIN, HIGH);
  Serial.printf("LED ON  | counter=%lu\\n", static_cast<unsigned long>(counter++));
  delay(500);

  digitalWrite(LED_PIN, LOW);
  Serial.println("LED OFF");
  delay(500);
}
```

## Verification record
Fill this section only after testing your own board.

| Check | Result |
|---|---|
| Board detected by computer | [record result] |
| Correct board and port selected | [record board/port] |
| Sketch compiled successfully | [yes/no + error if any] |
| Upload completed | [yes/no] |
| Serial output at 115200 baud | [record observation] |
| LED blinked as expected | [yes/no] |

## Troubleshooting
- **No serial port:** try a known data cable, another USB port, and the correct USB connector; install the board's USB-UART driver if needed.
- **Upload timeout:** close other serial-monitor sessions, select the correct port, and retry using the board's BOOT/RESET procedure.
- **No serial output:** confirm the baud rate is 115200 and check the USB CDC setting.
- **LED does not blink:** verify GPIO number, LED polarity, resistor connection, and common ground.

## Reflection
The first upload verifies the toolchain, board connection, GPIO configuration, and serial communication. Keep the actual compile/upload output and a photograph or screenshot of the physical setup as evidence.

## Evidence still required
- [ ] Screenshot of selected board and port.
- [ ] Successful compile/upload message.
- [ ] Serial Monitor screenshot from the board.
- [ ] Photo of LED wiring (if using an external LED).
