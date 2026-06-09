#include "command_handler.h"

#include <ArduinoJson.h>

#include "config.h"

// =====================================================
// Access global telemetry interval
// Defined in main.cpp
// =====================================================

extern unsigned long telemetryInterval;

// =====================================================
// Process Incoming MQTT Commands
// =====================================================

void processCommand(String message)
{
    StaticJsonDocument<256> doc;

    DeserializationError error =
        deserializeJson(doc, message);

    if (error)
    {
        LOG_ERROR(
            "Invalid JSON command received"
        );

        return;
    }

    String command =
        doc["command"] | "";

    // =================================================
    // REBOOT COMMAND
    // =================================================

    if (command == "reboot")
    {
        LOG_WARN(
            "Reboot command received"
        );

        delay(1000);

        ESP.restart();
    }

    // =================================================
    // CHANGE TELEMETRY INTERVAL
    // =================================================

    else if (
        command == "set_interval"
    )
    {
        int interval =
            doc["value"] | 10;

        // Convert seconds to milliseconds
        telemetryInterval =
            interval * 1000;

        LOG_INFO(
            "Telemetry interval updated to "
            + String(interval)
            + " seconds"
        );
    }

    // =================================================
    // UNKNOWN COMMAND
    // =================================================

    else
    {
        LOG_WARN(
            "Unknown command: "
            + command
        );
    }
}