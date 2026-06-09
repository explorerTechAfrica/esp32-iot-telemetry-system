#include "mqtt_manager.h"

#include <WiFi.h>
#include <ArduinoJson.h>

#include "config.h"
#include "wifi_manager.h"

#include "config.h"
#include "command_handler.h"

WiFiClient espClient;
PubSubClient mqttClient(espClient);

// =====================================================
// Setup MQTT
// =====================================================

void setupMQTT()
{
    mqttClient.setServer(MQTT_BROKER, MQTT_PORT);
    mqttClient.setCallback(mqttCallback);

    LOG_INFO("MQTT Initialized");
}

// =====================================================
// MQTT Connection Maintenance
// =====================================================

void maintainMQTTConnection()
{
    // Ensure WiFi is connected first
    if (!isWiFiConnected())
    {
        reconnectWiFi();
        return;
    }

    // Already connected
    if (mqttClient.connected())
    {
        return;
    }

    LOG_WARN("MQTT disconnected. Reconnecting...");

    while (!mqttClient.connected())
    {
        String clientId =
            String(DEVICE_ID) + "_" +
            String(random(1000, 9999));

        bool connected = mqttClient.connect(
            clientId.c_str()
        );

        if (connected)
        {
            LOG_INFO("MQTT Connected");

            // Subscribe to command topic
            mqttClient.subscribe(COMMAND_TOPIC);

            LOG_INFO(
                "Subscribed to: " +
                String(COMMAND_TOPIC)
            );

            // Publish online status
            mqttClient.publish(
                STATUS_TOPIC,
                "ONLINE"
            );

            publishDeviceRegistration();
        }
        else
        {
            LOG_ERROR(
                "MQTT Connection Failed. Retry in 5 sec"
            );

            delay(MQTT_RETRY_DELAY);
        }
    }
}

// =====================================================
// MQTT Loop
// =====================================================

void mqttLoop()
{
    mqttClient.loop();
}

// =====================================================
// Check MQTT Status
// =====================================================

bool isMQTTConnected()
{
    return mqttClient.connected();
}

// =====================================================
// Publish Telemetry
// =====================================================

bool publishTelemetry(String payload)
{
    if (!mqttClient.connected())
    {
        LOG_WARN("MQTT not connected");
        return false;
    }

    bool success = mqttClient.publish(
        TELEMETRY_TOPIC,
        payload.c_str()
    );

    if (success)
    {
        LOG_INFO("Telemetry Published");
    }
    else
    {
        LOG_ERROR("Telemetry Publish Failed");
    }

    return success;
}

// =====================================================
// Device Registration
// =====================================================

void publishDeviceRegistration()
{
    StaticJsonDocument<256> doc;

    doc["deviceId"] = DEVICE_ID;
    doc["firmwareVersion"] =
        FIRMWARE_VERSION;
    doc["ipAddress"] =
        getIPAddress();
    doc["status"] = "ONLINE";
    doc["timestamp"] =
        millis();

    String payload;
    serializeJson(doc, payload);

    mqttClient.publish(
        REGISTER_TOPIC,
        payload.c_str()
    );

    LOG_INFO("Device Registered");
    LOG_DEBUG(payload);
}

// =====================================================
// MQTT Callback
// Handles Remote Commands
// =====================================================

void mqttCallback(
    char* topic,
    byte* payload,
    unsigned int length
)
{
    String message;

    for (unsigned int i = 0;
         i < length;
         i++)
    {
        message += (char)payload[i];
    }

    LOG_INFO(
        "Command Received: " + message
    );

    processCommand(message);
}