# Architecture

```mermaid
flowchart LR
    A["ADC and interrupt flag"] --> B["Scheduler and diagnostic state"] --> C["Event ring and indicators"]
```

Use `pio run -e uno` to cross-build the Arduino Uno adapter. The ADC task samples every 50 ms, the edge interrupt signals a button change, and the foreground loop debounces and logs faults.

| Connection | Pin |
|---|---|
| ADC | A0 |
| Acknowledge | D2 |
| Warning and fault | D8 and D9 |
