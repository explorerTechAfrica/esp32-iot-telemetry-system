#include "offline_buffer.h"

#include <Arduino.h>
#include <LittleFS.h>

#include "config.h"
#include "mqtt_manager.h"

// =====================================================
// Save Telemetry to LittleFS Queue
// =====================================================

void saveTelemetry(String payload)
{
    File file = LittleFS.open(
        TELEMETRY_FILE,
        FILE_APPEND
    );

    if (!file)
    {
        LOG_ERROR(
            "Failed to open telemetry queue"
        );
        return;
    }

    // Save one JSON payload per line
    file.println(payload);

    file.close();

    LOG_INFO(
        "Telemetry buffered locally"
    );
}

// =====================================================
// Check if Queue Exists
// =====================================================

bool hasBufferedTelemetry()
{
    if (!LittleFS.exists(
        TELEMETRY_FILE
    ))
    {
        return false;
    }

    File file = LittleFS.open(
        TELEMETRY_FILE,
        FILE_READ
    );

    if (!file)
    {
        return false;
    }

    bool hasData =
        file.available();

    file.close();

    return hasData;
}

// =====================================================
// Resend Buffered Telemetry
// In Correct Order
// =====================================================

void resendBufferedTelemetry()
{
    if (!hasBufferedTelemetry())
    {
        return;
    }

    LOG_INFO(
        "Attempting buffered resend..."
    );

    File readFile = LittleFS.open(
        TELEMETRY_FILE,
        FILE_READ
    );

    if (!readFile)
    {
        LOG_ERROR(
            "Unable to open queue file"
        );
        return;
    }

    String unsentPayloads = "";

    while (readFile.available())
    {
        String payload =
            readFile.readStringUntil('\n');

        payload.trim();

        if (payload.length() == 0)
        {
            continue;
        }

        bool sent =
            publishTelemetry(payload);

        if (sent)
        {
            LOG_INFO(
                "Buffered telemetry sent"
            );

            delay(200);
        }
        else
        {
            LOG_WARN(
                "MQTT unavailable. "
                "Stopping resend."
            );

            // Keep remaining data
            unsentPayloads +=
                payload + "\n";

            while (readFile.available())
            {
                unsentPayloads +=
                    readFile.readStringUntil(
                        '\n'
                    ) + "\n";
            }

            break;
        }
    }

    readFile.close();

    // Rewrite queue file
    File writeFile =
        LittleFS.open(
            TELEMETRY_FILE,
            FILE_WRITE
        );

    if (!writeFile)
    {
        LOG_ERROR(
            "Failed to rewrite queue"
        );
        return;
    }

    writeFile.print(
        unsentPayloads
    );

    writeFile.close();

    LOG_INFO(
        "Queue synchronization complete"
    );
}