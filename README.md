# PulseGuard

Interrupt-Aware Sensor Fault Console. An Arduino Uno diagnostic console schedules ADC reads every 50 ms and records the eight most recent state transitions.

[Architecture](docs/ARCHITECTURE.md) · [Curriculum](docs/SYLLABUS_MAPPING.md) · [Evidence](docs/TEST_EVIDENCE.md) · [Status](STATUS.md)

## Setup and verification

Python 3 and g++ with C++17 support. PlatformIO Core 6.1.19 and Atmel AVR 5.1.0 compile the Arduino Uno diagnostics adapter.

### Run

Use `pio run -e uno` to cross-build the Arduino Uno adapter. The ADC task samples every 50 ms, the edge interrupt signals a button change, and the foreground loop debounces and logs faults.

```powershell
py scripts/verify.py
```

Use `python3 scripts/verify.py` on other platforms.

## Results and scope

- Twelve host checks covered rail faults, debounced recovery, sample starvation, timer rollover and ring-buffer eviction.

New local diagnostic implementation. Physical fault thresholds depend on the sensor and bench calibration.

## Limitations and next checks

The ADC fault bands are bench assumptions. Calibrate them against the physical sensor before applying the warning and fault thresholds.

## Attribution and license

See [attribution](docs/ORIGINALITY.md) for the implementation history and team context. The repository does not declare a project-wide open-source license.
