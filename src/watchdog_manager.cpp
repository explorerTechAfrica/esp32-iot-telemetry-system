#include "watchdog_manager.h"

#include <Arduino.h>
#include <esp_task_wdt.h>

#include "config.h"

// =====================================================
// Initialize Watchdog
// =====================================================

void initWatchdog()
{
    esp_task_wdt_init(
        WATCHDOG_TIMEOUT_SECONDS,
        true
    );

    esp_task_wdt_add(NULL);

    LOG_INFO(
        "Watchdog initialized"
    );
}

// =====================================================
// Feed Watchdog
// =====================================================

void feedWatchdog()
{
    esp_task_wdt_reset();

    LOG_DEBUG(
        "Watchdog fed"
    );
} 