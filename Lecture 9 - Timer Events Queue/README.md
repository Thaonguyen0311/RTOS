# Lecture 9 — Timer Events in a Queue

## Objective
Demonstrate an interrupt-driven periodic timer that posts event data to a FreeRTOS queue. A consumer task processes the event and prints it. The interrupt handler does not perform serial output or other blocking work.

## Data flow
1. Hardware timer generates a periodic interrupt.
2. ISR increments an event counter and calls `xQueueSendFromISR()`.
3. A consumer task blocks on `xQueueReceive()`.
4. The task prints the received event number and timestamp.
5. If the queue is full, the event is counted as dropped rather than blocking inside the ISR.

## Code
See `TimerEventsQueue.ino`. It targets ESP32 Arduino core 3.x timer APIs. If your installed ESP32 Arduino core is 2.x, the timer initialization API differs; update it to match your installed core.

## Questions
- **Why use `xQueueSendFromISR()`?** The regular queue API may block and is not ISR-safe. The FromISR API is designed for interrupt context.
- **Why defer processing to a task?** ISR execution should be short and deterministic. Serial output and longer processing belong in a task.
- **Why call `portYIELD_FROM_ISR()`?** If sending the event wakes a higher-priority task, the scheduler can switch to it immediately after the ISR.
- **What happens if the queue is full?** The send fails; this example increments a dropped-event counter. A real system must choose an appropriate queue length and loss/recovery policy.

## Test checklist
- [ ] Confirm ESP32 Arduino core version.
- [ ] Compile and upload.
- [ ] Verify events arrive approximately once per second.
- [ ] Temporarily add a delay in the consumer task to observe queue overflow/drop behavior.
- [ ] Capture serial output from the physical board.
