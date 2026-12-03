# Real-Time Systems — Savonia 2026 Portfolio

This repository documents my practical work for **Real Time Systems (EFS8050), Savonia UAS, 2026**. It contains ESP32-S3 and FreeRTOS sketches, explanations, experiment notes, and project evidence.

## Hardware and development environment

- Board used in the project work: ESP32-S3-DevKitC-1
- Framework: Arduino with the FreeRTOS kernel supplied by the ESP32 Arduino core
- IDE/build tools: Arduino IDE 2.x and PlatformIO
- Serial Monitor: 115200 baud

## Repository map

| Folder | Topic | Current contents |
|---|---|---|
| Lecture 1 - ESP32 Starter/ | First ESP32-S3 upload | Blink sketch and setup/evidence checklist |
| Lecture 2 - ESP32 RGB LED Lab/ | RGB LED and FreeRTOS tasks | Onboard RGB LED, task priorities, queue communication |
| Lecture 2 - First FreeRTOS Project/ | Tasks, timing, priorities, task states | Two periodic tasks and explanation |
| Lecture 3 - Scheduler/ | Scheduler and preemption investigation | Priority experiment, code, observations |
| Lecture 3 - Task Control/ | Task control and independent activities | Task suspend/resume and serial commands |
| Lecture 4 - Memory Detective/ | Memory allocation | Heap measurements, explanation, measurement sketch |
| Lecture 5 - Queue/ | Queue producer/consumer | Temperature producer and consumer |
| Lecture 6 - Mutex Challenge/ | Protecting a task parameter | Mutex sketch and discussion |
| Lecture 7 - Semaphores/ | Sharing a buffer with semaphores | Counting semaphores, mutex, producer/consumer |
| Lecture 8 - Software Timer/ | Timed study session | FreeRTOS software timer and command handling |
| Lecture 9 - Timer Events Queue/ | Timer events in a queue | Hardware timer ISR and queue consumer |
| Lecture 10 - Deadlock/ | Deadlock | Reproducible circular-wait demo with timeout recovery |
| Lecture 10 - Starvation/ | Starvation | Bounded CPU starvation demonstration |
| Lecture 11 - Priority Inversion/ | Priority inversion | Mutex vs binary semaphore comparison |
| Lecture 12 - Multicore/ | Dual-core data acquisition and processing | Core-pinned producer/consumer with queue |
| LED Pattern Control Panel/ | Practical FreeRTOS project | Firmware, architecture diagrams, serial log, demo video |
| Project_Report/ | Project documentation | Report draft and presentation outline |

## Working with the sketches

Open the folder containing the required .ino file in Arduino IDE, or open LED Pattern Control Panel/ as a PlatformIO project. Check the board profile, serial port, USB CDC setting, and ESP32 Arduino core version before uploading.

Most exercises are written for an ESP32-S3. The hardware timer example in Lecture 9 - Timer Events Queue/ uses the ESP32 Arduino core 3.x timer API. Review the notes in that folder if using core 2.x.

## Evidence and academic integrity

Some README files include measured values or screenshots from earlier experiments. New examples written to fill gaps are clearly documented as **reference implementations**. Expected output in a README is not the same as a measured result.

Before final submission:
- Run each new sketch on the target board (or document any simulator used).
- Replace all [record result] / evidence checklist placeholders with real observations.
- Add Serial Monitor screenshots or photos where requested.
- Check every assignment's exact instructions on Moodle and adapt the reference implementation where needed.
- Upload each required file to the corresponding Moodle assignment.

**This repository records GitHub work only. It does not prove that an assignment has been submitted or graded on Moodle.**

## Project

The main project is the LED Pattern Control Panel (LED Pattern Control Panel/README.md). A report draft and slide-by-slide presentation outline are in Project_Report/.
