# Moodle / GitHub Assignment Status — Real Time Systems 2026

Course: **4_EFS8050-3005 — Real Time Systems, Torunoglu, 2026**  
Moodle course: https://moodle.savonia.fi/course/view.php?id=8478  
Repository: https://github.com/Thaonguyen0311/RTOS  
Checked: 3 December 2026

> This file tracks the presence of course-related material in GitHub. It does **not** show Moodle submission status or grading. The Moodle course page was readable, but individual submission receipts and grades were not confirmed.

## Assignment checklist

| Moodle activity | GitHub material | Status / next action |
|---|---|---|
| Lecture 1 Lab 1 — Getting Started with ESP32-S3 and Arduino IDE | `Lecture 1 - ESP32 Starter/` | Reference blink sketch and setup guide added. Check the exact lab pin requirements, upload to the board, and add real compile/upload/serial evidence. |
| Lecture 1 Quiz | Moodle quiz only | Not represented in GitHub; attempt and review it in Moodle. |
| Lecture 2 Lab 1 — First FreeRTOS Project | `Lecture 2 - First FreeRTOS Project/` | Reference periodic-task implementation and explanations added. Compile, run, and record observations. |
| Lecture 3 Lab 1 — Scheduler and Preemption | `Lecture 3 - Scheduler/` | Existing code and report; Task B priority is now configurable for 1, 2, and 3. Re-run each scenario and confirm the observations/screenshots. |
| Lecture 3 Lab 2 — Task Control | `Lecture 3 - Task Control/` | Existing sketch and README. Known priorities/core filled in; actual observation cells and screenshot files still need checking/adding. |
| Lecture 4 Lab 1 — Memory Detective | `Lecture 4 - Memory Detective/` | Existing measurement notes plus a runnable stack-size measurement sketch. Repeat both 4096-byte and 8192-byte trials and keep the values produced by the board. |
| Lecture 5 Lab 1 — FreeRTOS Queue | `Lecture 5 - Queue/` | Existing producer/consumer sketch and README. Add a real Serial Monitor screenshot and confirm FIFO behavior on the board. |
| Lecture 6 — Mutex Challenge | `Lecture 6 - Mutex Challenge/` | Existing code and explanation; incomplete answer in the README was completed. Verify the sketch and discuss why a static/owned parameter object is safer in production. |
| Project — Report, Code and Presentation | `LED Pattern Control Panel/`, `Project_Report/` | Existing firmware, architecture diagrams, serial log, and demo video. Report and presentation outline added. Editable DOCX and PPTX are attached in this conversation; fill in student/group information and review before submission. |
| Lecture 7 — Sharing a Buffer with Semaphores | `Lecture 7 - Semaphores/` | Reference producer/consumer implementation with counting semaphores and mutex added. Compile and capture actual board output. |
| Lecture 8 — Timed Study Session | `Lecture 8 - Software Timer/` | Reference software-timer session implementation added. Run start/pause/reset and verify timing on the board. |
| Lecture 9 — Timer Events in a Queue | `Lecture09_TimerEventsLecture 5 - Queue/` | Hardware timer ISR + queue consumer example added for ESP32 Arduino core 3.x. Confirm core version, compile, and verify event output. |
| Lecture 10 — Deadlock | `Lecture 10 - Deadlock/` | Bounded circular-wait demo with timeout recovery added. Run and record the timeout/recovery behavior. |
| Lecture 10 — Starvation | `Lecture 10 - Starvation/` | Bounded same-core priority demonstration added. Run and verify low-priority progress during the recovery interval. |
| Lecture 11 — Priority Inversion | `Lecture 11 - Priority Inversion/` | Mutex-vs-binary-semaphore comparison added. Run both `USE_MUTEX=1` and `USE_MUTEX=0` variants; record actual behavior. |
| Lecture 12 — Dual-Core Data Acquisition and Processing | `Lecture 12 - Multicore/` | Reference core-pinned producer/consumer implementation added. Confirm dual-core board configuration and record both core IDs. |

## Other course activities

- **RTOS Practice Quiz — All Topics:** not answered in this repository.
- **Final Exam — 2026:** not answered in this repository.
- **Lecture 13 Bonus Project — Vibration Monitor Node:** course materials are listed on Moodle; no separate implementation was added as part of this pass.

## Important remaining work

1. Read each assignment's full Moodle instructions and adapt the reference examples where exact pin mappings, required functions, or experiment parameters differ.
2. Compile and run each sketch on the ESP32-S3 or the simulator explicitly permitted by the assignment.
3. Replace placeholders and add only genuine screenshots, measurements, and observations.
4. Upload the required deliverables to their Moodle activities and confirm Moodle displays the submission receipt/status.
5. Be prepared to explain all code, synchronization choices, timing behavior, limitations, and any AI-assisted changes during the oral demonstration.

The Moodle course page listed **30 November 2026** as the general assignment submission deadline and **Week 49** for the final examination. Check Moodle announcements and the lecturer for any extension or make-up arrangement.
