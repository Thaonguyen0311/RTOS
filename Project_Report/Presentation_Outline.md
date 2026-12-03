# Project Presentation — LED Pattern Control Panel

A suggested 7-slide presentation structure. Add your own name/group, photos of the physical setup, and a screenshot from the board before presenting.

## Slide 1 — Title and motivation
**LED Pattern Control Panel using FreeRTOS on ESP32-S3**
- Real-time embedded controller with button and potentiometer inputs.
- Three LED patterns with start/stop and variable speed.
- Goal: demonstrate task separation and queue-based communication.

**Speaker notes:** Introduce the practical problem: one part of the firmware reads user inputs while another controls the LEDs. Explain why separating these responsibilities helps maintain clear timing and code ownership.

## Slide 2 — Hardware and connections
- ESP32-S3-DevKitC-1.
- Three discrete LEDs: GPIO 5, 6, 7 (each with a current-limiting resistor).
- Push button: GPIO 15 to GND using internal pull-up.
- Potentiometer: wiper on GPIO 4, outer terminals to 3.3 V and GND.

**Visual:** Add a photo of the actual wired board and label the pins.

## Slide 3 — FreeRTOS task architecture
- Task_Input, priority 3: button debounce, short/long press detection, ADC sampling.
- Task_LED, priority 2: pattern selection, run state, LED output updates.
- The LED task is the single owner of output pins.

**Visual:** Use docs/architecture.svg.

## Slide 4 — Queue communication and timing
- commandQueue: length 8, carries NEXT_PATTERN and TOGGLE_RUN.
- speedQueue: length 1, stores latest speed interval using xQueueOverwrite().
- Input polling: 10 ms button loop and 50 ms potentiometer sample.
- LED interval: approximately 100–1000 ms.

**Visual:** Use docs/input-flow.svg.

## Slide 5 — User interaction and patterns
- Short press: select next pattern.
- Long press (≥700 ms): start/stop animation.
- Potentiometer: changes animation interval.
- Patterns: running light, alternating LEDs, blink all.

**Visual:** Add 3 still frames from the recorded demo, one per pattern.

## Slide 6 — Test evidence and observations
- Serial log shows controller startup.
- Potentiometer updates include values near both ends of the configured range.
- Pattern selection events and LED STARTED are present in the captured log.
- Demo video is stored in logs/LED_Pattern_Control.mp4.

**Visual:** Add a screenshot of the Serial Monitor and an image from the video. Only describe behavior that you personally confirmed on the board.

## Slide 7 — Limitations, improvements, conclusion
- Non-blocking command sends can drop a command if the queue is full.
- Add failure counters, button tests, and measured timing accuracy.
- FreeRTOS tasks and queues separate input processing from output control.
- Main learning: task scheduling, priorities, timing, queues, and hardware integration.

**Speaker notes:** Be ready to explain why the queue has length 1 for speed values, why the input task does not control LEDs directly, and what happens if a command cannot be enqueued.
