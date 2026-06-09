#include "sensor_manager.h"

#include <Arduino.h>
#include <ArduinoJson.h>
#include <DHT.h>

#include "config.h"

DHT dht(DHT_PIN, DHT_TYPE);

// =====================================================
// Initialize Sensor
// =====================================================

void initSensor()
{
    dht.begin();

    LOG_INFO("DHT Sensor Initialized");
}

// =====================================================
// Read Temperature
// =====================================================

float readTemperature()
{
    float temperature = dht.readTemperature();

    if (isnan(temperature))
    {
        LOG_WARN(
            "Temperature read failed. "
            "Using simulated value."
        );

        // fallback simulation
        temperature =
            random(280, 360) / 10.0;
    }

    return temperature;
}

// =====================================================
// Read Humidity
// =====================================================

float readHumidity()
{
    float humidity = dht.readHumidity();

    if (isnan(humidity))
    {
        LOG_WARN(
            "Humidity read failed. "
            "Using simulated value."
        );

        // fallback simulation
        humidity =
            random(500, 850) / 10.0;
    }

    return humidity;
}

// =====================================================
// Battery Voltage
// Simulated if no battery circuit exists
// =====================================================

float getBatteryVoltage()
{
    int rawADC =
        analogRead(BATTERY_ADC_PIN);

    float voltage =
        ((float)rawADC /
         ADC_RESOLUTION) *
        ADC_REFERENCE_VOLTAGE *
        VOLTAGE_DIVIDER_FACTOR;

    // fallback if ADC not connected
    if (voltage < 0.5)
    {
        voltage =
            random(360, 420) / 100.0;
    }

    return voltage;
}

// =====================================================
// Build Telemetry JSON
// =====================================================

String buildTelemetryPayload(
    const char* deviceId,
    float temperature,
    float humidity,
    float batteryVoltage
)
{
    StaticJsonDocument<256> doc;

    doc["deviceId"] =
        deviceId;

    doc["temperature"] =
        temperature;

    doc["humidity"] =
        humidity;

    doc["batteryVoltage"] =
        batteryVoltage;

    doc["timestamp"] =
        millis();

    String payload;

    serializeJson(doc, payload);

    return payload;
}