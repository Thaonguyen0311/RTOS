# Lecture 10 — Starvation

## Objective
Demonstrate CPU starvation: a continuously Ready high-priority task prevents a lower-priority task on the same core from getting CPU time.

## Demonstration
The high-priority task performs a 1.5-second CPU-bound burst without blocking. The low-priority task increments a counter while it is scheduled. The high-priority task records the counter before and after the burst, then delays for 100 ms so the low-priority and idle tasks can run before the next trial.

This is deliberately a short demonstration. Do not remove the recovery delay or make the busy interval longer: starving the ESP32 idle task for too long can trigger the task watchdog.

## Code
See \`StarvationDemo.ino\`.

## Questions
**What is starvation?** A task is ready to run but repeatedly fails to receive CPU time or a required resource because other tasks are favored.

**Why is the low-priority counter unchanged during the high-priority burst?** Both tasks are pinned to the same core. The higher-priority task stays Ready/Running and does not block during its burst, so the scheduler does not select the lower-priority task.

**How can starvation be reduced?** Use appropriate priorities, ensure tasks block or yield when idle, bound CPU bursts, use event-driven synchronization, and monitor execution-time budgets.

**Is starvation the same as deadlock?** No. In starvation, the system continues to make progress but one task is denied service. In deadlock, the involved tasks wait indefinitely for resources held by each other.

## Test checklist
- [ ] Upload and monitor the output.
- [ ] Observe that the lower-priority counter barely changes during each high-priority burst.
- [ ] Observe that it increases during the 100 ms recovery window.
- [ ] Add actual serial output and note the board/core configuration.
