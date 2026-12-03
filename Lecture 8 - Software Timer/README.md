# Lecture 8 — Assignment: Timed Study Session

## Objective
Use a FreeRTOS software timer to generate one-second timer events for a study session. Timer callbacks execute in the FreeRTOS timer service task, so this implementation keeps the callback short and sends an event to a separate task for processing and Serial output.

## Behavior
- Type `start` in Serial Monitor to start/resume the timer.
- Type `pause` to stop it.
- Type `reset` to reset the elapsed time to zero.
- The app task reports elapsed time as mm:ss.
- The example marks a 25-minute study session complete and stops the timer.

## Code
See `TimedStudySession.ino`.

## Questions and answers
1. **What is a software timer?** A FreeRTOS object that runs a callback after a specified period or repeatedly at a configured interval.
2. **Why not print directly in the timer callback?** The callback runs in the timer service task. Long or blocking work there can delay other timer callbacks and timer commands.
3. **What is the difference between one-shot and auto-reload timers?** A one-shot timer expires once. An auto-reload timer restarts itself after each expiry until stopped.
4. **How is the callback communicated to the application?** It sends a small event to a queue using a zero wait time; a normal task receives the event and performs the slower work.
5. **What happens when the 25-minute limit is reached?** The session task reports completion and stops the software timer.

## Testing
- [ ] Start, pause, resume, and reset from Serial Monitor.
- [ ] Confirm elapsed time advances once per second.
- [ ] For a quick test, temporarily change `STUDY_DURATION_SECONDS` to 10 and verify automatic completion.
- [ ] Restore 1500 seconds for the final demonstration.
- [ ] Add a real Serial Monitor screenshot.

## Reflection
The software timer provides time-based events without dedicating a task to repeatedly polling the clock. Keeping the callback short and moving reporting to a separate task improves responsiveness.
