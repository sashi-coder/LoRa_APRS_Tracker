# APRSTRK-LLR-0042 — ESP32 Task Watchdog Timer (TWDT) Compliance

## Requirement (verbatim)

> The software SHALL initialize the ESP32 Task Watchdog Timer (TWDT) during
> `setup()` with a timeout of 8000 ms, SHALL feed it at least once per
> `loop()` iteration in `src/main.cpp`, and SHALL panic-reset the MCU (not
> silently continue) if any task fails to feed it within the configured window.
> This is required because the tracker runs unattended in the field
> (balloon/vehicle) and a hang in the GPS/LoRa TX path (e.g., `TinyGPSPlus`
> parsing stall or `LoRa.beginPacket()`/`endPacket()` blocking) currently has
> no recovery path other than manual power-cycle.

## Implementation locations

| Role | File | Line | Symbol |
|------|------|------|--------|
| TWDT init (8 s, panic=true) + task subscription | `src/LoRa_APRS_Tracker.cpp` | **123** | `setup_watchdog()` |
| TWDT feed — once per `loop()` iteration | `src/LoRa_APRS_Tracker.cpp` | **128** | `feed_watchdog()` |

Both call sites are tagged with the comment `// APRSTRK-LLR-0042` for
traceability.

The implementation is encapsulated in a dedicated module:

| File | Purpose |
|------|---------|
| `src/watchdog.h` | Public API: `setup_watchdog()` / `feed_watchdog()` |
| `src/watchdog.cpp` | Wraps `esp_task_wdt_init()`, `esp_task_wdt_add()`, `esp_task_wdt_reset()` |

## Rationale and verification note

`setup_watchdog()` calls `esp_task_wdt_init(8, true)` — timeout 8 seconds,
`panic = true` — then `esp_task_wdt_add(NULL)` to subscribe the Arduino loop
task.  `feed_watchdog()` calls `esp_task_wdt_reset()` and is placed as the
**first statement** inside `loop()`, before `userButton.tick()`, GPS serial
reads, APRS packet construction, or LoRa SPI transfers.  This means the full
8-second budget is available for every blocking operation that follows in a
single loop iteration.  If any of those operations stalls — for example the
LoRa SPI bus hangs inside `LoRa.beginPacket()` or `LoRa.endPacket()`, or
`TinyGPSPlus` enters an unexpected parsing loop — `feed_watchdog()` will not
be reached on the next iteration, the TWDT counter will expire after 8 seconds,
and the ESP-IDF panic handler will fire, printing a diagnostic backtrace to
UART and performing a hard reset.  The device therefore self-recovers without
any manual power-cycle, satisfying the field-ops safety requirement.  The
`panic = true` flag is critical: without it the TWDT would only log a warning
and continue, which is explicitly prohibited by the requirement.
