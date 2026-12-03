# Lecture 12 — Dual-Core Data Acquisition and Processing

## Objective
Separate data acquisition and data processing across the two ESP32-S3 CPU cores. The producer samples a simulated sensor value and sends a timestamped record through a FreeRTOS queue. The consumer processes each sample on the other core.

## Design
- Producer task pinned to Core 0: generates a sample every 100 ms.
- Consumer task pinned to Core 1: calculates a running average and reports the sample.
- A queue provides thread-safe data transfer between cores.
- The queue copies each message. The dropped-sample diagnostic counter is protected by a cross-core critical section.

## Code
See \`DualCoreDataProcessing.ino\`.

## Questions
**Why use a queue between cores?** FreeRTOS queues provide synchronization and copy messages safely between producer and consumer tasks. They avoid unsynchronized access to shared data.

**Does pinning tasks guarantee speed-up?** No. It controls affinity but does not automatically make the system faster. Task workload, queue contention, memory access, and other system tasks affect performance.

**What is the role of the queue length?** It absorbs short bursts. If the consumer is slower and the queue becomes full, a non-blocking send may fail; this example counts dropped samples.

**How can the design be extended for a real sensor?** Replace the simulated value with a bounded sensor read in the acquisition task, keep the acquisition period deterministic, and send a timestamped structure to the processing task.

## Test checklist
- [ ] Confirm the ESP32-S3 is running the dual-core configuration.
- [ ] Compile and upload.
- [ ] Confirm producer reports Core 0 and consumer reports Core 1.
- [ ] Check that sequence numbers are processed in order.
- [ ] Increase processing delay and observe queue drops.
- [ ] Add actual Serial Monitor evidence.

## Limitations
The sample data is simulated using a deterministic waveform. This is a demonstration of multicore task partitioning and queue communication, not a measurement from a physical sensor.
