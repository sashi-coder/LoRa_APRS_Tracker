#include "watchdog.h"

#include <Arduino.h>
#include <esp_task_wdt.h>

/* TWDT timeout in seconds (requirement specifies 8000 ms). */
static const uint32_t WATCHDOG_TIMEOUT_S = 8U;

// cppcheck-suppress unusedFunction
void setup_watchdog(void) {
  /*
   * Initialise the Task Watchdog Timer with an 8-second timeout.
   * panic=true: if the subscribed task does not call esp_task_wdt_reset()
   * within the window the ESP-IDF panic handler fires and the MCU reboots —
   * no silent continuation.
   *
   * esp_task_wdt_init() may return ESP_ERR_INVALID_STATE if the TWDT was
   * already initialised by the bootloader/sdkconfig; that is harmless here
   * because we immediately subscribe the current task regardless.
   */
  esp_task_wdt_init(WATCHDOG_TIMEOUT_S, true /* panic on timeout */);

  /*
   * Subscribe the Arduino loop task (the task currently running setup()) to
   * the TWDT.  Passing NULL subscribes whichever FreeRTOS task is executing
   * this call, which is the same task that will run loop().
   */
  esp_task_wdt_add(NULL);
}

// cppcheck-suppress unusedFunction
void feed_watchdog(void) {
  /* Reset the TWDT counter for the current task. */
  esp_task_wdt_reset();
}
