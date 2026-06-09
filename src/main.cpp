#include <Arduino.h>
#include <LittleFS.h>

#include "config.h"
#include "wifi_manager.h"
#include "mqtt_manager.h"
#include "sensor_manager.h"
#include "offline_buffer.h"
#include "watchdog_manager.h"

// =====================================================
// FreeRTOS Task Handles
// =====================================================

TaskHandle_t telemetryTaskHandle = NULL;
TaskHandle_t watchdogTaskHandle = NULL;
TaskHandle_t mqttTaskHandle = NULL;

// =====================================================
// Global Runtime Variables
// ====================================================
    
unsigned long telemetryInterval =
    TELEMETRY_INTERVAL_MS;

// =====================================================
// Telemetry Task
// Reads sensors and publishes telemetry
// =====================================================

void telemetryTask(void *parameter)
{
    while (true)
    {
        float temperature =
            readTemperature();

        float humidity =
            readHumidity();

        float batteryVoltage =
            getBatteryVoltage();

        String payload =
            buildTelemetryPayload(
                DEVICE_ID,
                temperature,
                humidity,
                batteryVoltage
            );

        LOG_INFO(
            "Telemetry Payload:"
        );

        LOG_DEBUG(payload);

        // If MQTT connected -> publish
        if (isMQTTConnected())
        {
            bool sent =
                publishTelemetry(payload);

            if (!sent)
            {
                saveTelemetry(payload);
            }

            // resend queued messages
            resendBufferedTelemetry();
        }
        else
        {
            // Save offline
            saveTelemetry(payload);
        }

        vTaskDelay(
            pdMS_TO_TICKS(
                telemetryInterval
            )
        );
    }
}

// =====================================================
// MQTT Maintenance Task
// Maintains MQTT connection and loop
// =====================================================

void mqttTask(void *parameter)
{
    while (true)
    {
        maintainMQTTConnection();

        if (isMQTTConnected())
        {
            mqttLoop();
        }

        vTaskDelay(
            pdMS_TO_TICKS(100)
        );
    }
}

// =====================================================
// Watchdog Task
// Prevents system hanging
// =====================================================

void watchdogTask(void *parameter)
{
    while (true)
    {
        feedWatchdog();

        vTaskDelay(
            pdMS_TO_TICKS(5000)
        );
    }
}

// =====================================================
// Setup
// =====================================================

void setup()
{
    Serial.begin(115200);

    delay(1000);

    LOG_INFO(
        "=================================="
    );
    LOG_INFO(
        "Fuelmetrics IoT Device Booting"
    );
    LOG_INFO(
        "Firmware Version: "
        + String(FIRMWARE_VERSION)
    );
    LOG_INFO(
        "=================================="
    );

    // =================================
    // Initialize File System
    // =================================

    if (!LittleFS.begin(true))
    {
        LOG_ERROR(
            "LittleFS Mount Failed"
        );
    }
    else
    {
        LOG_INFO(
            "LittleFS Mounted"
        );
    }

    // =================================
    // Initialize Watchdog
    // =================================

    initWatchdog();

    // =================================
    // Initialize Sensor
    // =================================

    initSensor();

    // =================================
    // WiFi Connection
    // =================================

    connectWiFi();

    // =================================
    // MQTT Setup
    // =================================

    setupMQTT();

    // =================================
    // Create FreeRTOS Tasks
    // =================================

    xTaskCreatePinnedToCore(
        telemetryTask,
        "TelemetryTask",
        4096,
        NULL,
        1,
        &telemetryTaskHandle,
        1
    );

    xTaskCreatePinnedToCore(
        mqttTask,
        "MQTTTask",
        4096,
        NULL,
        2,
        &mqttTaskHandle,
        1
    );

    xTaskCreatePinnedToCore(
        watchdogTask,
        "WatchdogTask",
        2048,
        NULL,
        3,
        &watchdogTaskHandle,
        0
    );

    LOG_INFO(
        "All tasks started"
    );
}

// =====================================================
// Main Loop
// FreeRTOS handles execution
// =====================================================

void loop()
{
    vTaskDelay(
        pdMS_TO_TICKS(1000)
    );
}