#ifndef WATCHDOG_H_
#define WATCHDOG_H_

/**
 * @file watchdog.h
 * @brief Task Watchdog Timer (TWDT) helpers for LoRa APRS Tracker.
 *
 * Wraps the ESP-IDF esp_task_wdt_* API so that the Arduino loop task is
 * monitored with an 8-second timeout and a panic-reset on expiry.
 *
 * APRSTRK-LLR-0042: The software SHALL initialize the ESP32 TWDT during
 * setup() with a timeout of 8000 ms and SHALL panic-reset the MCU if any
 * task fails to feed it within the configured window.
 */

/**
 * @brief Initialise the TWDT and subscribe the current (loop) task.
 *
 * Must be called once from setup(), after all peripheral init is complete.
 * Configures an 8-second timeout with panic=true so that a stuck loop
 * iteration triggers an immediate panic-reset rather than a silent continue.
 */
void setup_watchdog(void);

/**
 * @brief Feed (reset) the TWDT on behalf of the current task.
 *
 * Must be called at least once per loop() iteration.  Placing the call at
 * the very top of loop() ensures that any blocking operation that follows
 * (GPS parsing, LoRa SPI transfer, display update) is covered by the full
 * 8-second window.
 */
void feed_watchdog(void);

#endif /* WATCHDOG_H_ */
