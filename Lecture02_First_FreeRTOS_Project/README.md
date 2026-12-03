# Lecture 2 — First FreeRTOS Project: Tasks, Timing, Priorities and States

## Objective
Run two independent periodic activities as FreeRTOS tasks. Observe how task priorities affect scheduling and how `vTaskDelayUntil()` supports periodic execution.

## Task design
- `fastTask`: priority 2, reports a fast periodic event every 500 ms.
- `slowTask`: priority 1, reports a slower periodic event every 1000 ms.
- Both tasks use `vTaskDelayUntil()` so their periods are measured from the previous wake time rather than from the end of their work.
- Each task reports its task name and core. The serial output may interleave because tasks are scheduled independently.

## Code

See `FirstFreeRTOSProject.ino` in this folder.

## Expected observations
- Both tasks make progress concurrently from the application's perspective.
- The fast task should report approximately twice as often as the slow task.
- A task that calls `vTaskDelayUntil()` enters the Blocked state until its next release time.
- A Ready task is eligible to run; a Running task is currently using a CPU core.
- A higher-priority Ready task can preempt a lower-priority Running task on the same core.

## Questions
**1. What is a FreeRTOS task?** A task is an independently schedulable execution context with its own stack, priority, and state.

**2. What is the difference between `vTaskDelay()` and `vTaskDelayUntil()`?** `vTaskDelay()` waits for a duration after the call. `vTaskDelayUntil()` targets an absolute periodic wake-up time based on the previous release, which reduces accumulated drift in periodic tasks.

**3. What are the main task states?** Running (currently executing), Ready (can execute but waiting for CPU), Blocked (waiting for time/event), and Suspended (explicitly removed from scheduling until resumed).

**4. Does a higher priority mean a task runs on both cores?** No. Priority selects among eligible tasks on a given core. Core affinity and available cores also matter.

## Test checklist
- [ ] Compile and upload to the ESP32-S3.
- [ ] Capture at least 10 seconds of Serial Monitor output at 115200 baud.
- [ ] Compare the observed reporting frequency of the two tasks.
- [ ] Change priorities and record whether the visible scheduling changes.
- [ ] Add a screenshot and board/core details.

## Note
The task names, periods, and priorities above are a clean reference implementation derived from the assignment title, not a claim that they match every parameter in the teacher's original sheet. Adjust them if the Moodle assignment gives exact values.
