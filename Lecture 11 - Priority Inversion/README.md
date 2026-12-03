# Lecture 11 — Priority Inversion

## Objective
Demonstrate how a low-priority task holding a shared resource can delay a high-priority task when a medium-priority task preempts the resource owner. Compare a FreeRTOS mutex (which supports priority inheritance) with a binary semaphore (which does not).

## How to run
1. Upload with \`USE_MUTEX 1\` to test a FreeRTOS mutex.
2. Observe the low-priority owner’s effective priority rise when the high-priority task blocks on the mutex.
3. Change \`USE_MUTEX\` to \`0\`, rebuild, and upload again.
4. Compare the behavior when using a binary semaphore, which does not implement mutex priority inheritance.

## Task arrangement
- Low priority (1): acquires the resource and holds it for approximately 700 ms in short delay intervals.
- Medium priority (2): performs periodic CPU work.
- High priority (3): waits until the low task owns the resource, then requests it and blocks.
- All tasks are pinned to Core 0 so the priority interaction is visible on one scheduler.

## Questions
**What is priority inversion?** A high-priority task is indirectly delayed by a lower-priority task that holds a resource it needs, while medium-priority work can make the delay worse.

**What does priority inheritance do?** When a high-priority task blocks on a mutex held by a lower-priority task, the mutex temporarily raises the owner’s effective priority. This helps the owner run and release the mutex sooner.

**Why compare a mutex with a binary semaphore?** A FreeRTOS mutex includes priority inheritance; a binary semaphore is a signaling primitive and does not provide that mechanism.

**Does priority inheritance solve every scheduling problem?** No. It mitigates a particular form of priority inversion but does not prevent deadlocks, poor lock design, or unbounded critical sections.

## Test checklist
- [ ] Compile and upload with \`USE_MUTEX 1\`.
- [ ] Observe the low task priority change from 1 to 3 while the high task waits.
- [ ] Compile and upload with \`USE_MUTEX 0\`.
- [ ] Compare the high task wait time / medium task progress.
- [ ] Add real Serial Monitor screenshots for both runs.

## Evidence note
The code is a learning demonstration. Use the actual measurements from your own ESP32-S3; do not report the expected timing as measured data.
