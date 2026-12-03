# Lecture 10 — Deadlock

## Objective
Show the circular-wait condition that can cause deadlock when two tasks lock two resources in opposite order. The sketch uses a timeout so the demonstration recovers instead of permanently freezing the board.

## Demonstration
- Task A locks mutex A, then tries to lock mutex B.
- Task B locks mutex B, then tries to lock mutex A.
- An event-group barrier makes both tasks hold their first mutex before either tries the second.
- Both tasks therefore wait for a resource held by the other.
- A finite timeout detects the deadlock and both tasks release their first mutex so the test can finish safely.

## Four necessary conditions
1. **Mutual exclusion:** a resource can be held by only one task at a time.
2. **Hold and wait:** a task holds one resource while waiting for another.
3. **No preemption:** resources are released voluntarily rather than forcibly taken away.
4. **Circular wait:** tasks form a cycle, each waiting for a resource held by the next.

## Code
See \`DeadlockDemo.ino\`.

## Questions
**What causes the deadlock?** The tasks acquire the same two mutexes in opposite order, creating a circular wait.

**Why use an event-group barrier?** It makes the demonstration reproducible by ensuring both tasks own their first mutex before requesting the second.

**Why use a timeout?** A real deadlock could block both tasks forever. A timeout allows the demo to detect the condition, report it, release the held resource, and recover.

**How can deadlock be prevented?** Use a consistent global lock order, avoid holding locks while waiting for unrelated work, reduce nested locking, or use a single owner task for shared resources.

## Test checklist
- [ ] Compile and upload to ESP32-S3.
- [ ] Observe both tasks reporting a timeout (or one timeout followed by the other acquiring after recovery).
- [ ] Confirm the system continues running after the test.
- [ ] Add actual Serial Monitor output.

## Evidence note
The printed messages are expected behavior from the design. Capture actual output from the board before claiming the experiment was measured.
