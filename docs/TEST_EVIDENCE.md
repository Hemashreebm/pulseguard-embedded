# Verification evidence

- An Arduino Uno diagnostic console schedules ADC reads every 50 ms and records the eight most recent state transitions.
- Twelve host checks covered rail faults, debounced recovery, sample starvation, timer rollover and ring-buffer eviction.

[Command output](../logs/verification.txt) · [Generated artifact](../examples/events.csv)

PlatformIO cross-build passed for `uno`. [Build log excerpt](../logs/board-build.txt)
