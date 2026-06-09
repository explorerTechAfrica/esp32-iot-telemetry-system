#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

// =====================================================
// Device Configuration
// =====================================================

#define DEVICE_ID "chicken_pen_1"
#define FIRMWARE_VERSION "1.0.0"

// =====================================================
// WiFi Credentials
// =====================================================

#define WIFI_SSID "UI Design Studio 2"
#define WIFI_PASSWORD "G65N200c63#"

// =====================================================
// MQTT Configuration
// =====================================================

#define MQTT_BROKER "broker.hivemq.com"
#define MQTT_PORT 1883

#define TELEMETRY_TOPIC \
"fuelmetrics/chicken_pen_1/telemetry"

#define COMMAND_TOPIC \
"fuelmetrics/chicken_pen_1/cmd"

#define STATUS_TOPIC \
"fuelmetrics/chicken_pen_1/status"

#define REGISTER_TOPIC \
"fuelmetrics/chicken_pen_1/register"

#define MQTT_RETRY_DELAY 5000

// =====================================================
// Sensor Configuration
// =====================================================

#define DHT_PIN 4
#define DHT_TYPE DHT22

#define BATTERY_ADC_PIN 34

#define ADC_RESOLUTION 4095.0
#define ADC_REFERENCE_VOLTAGE 3.3
#define VOLTAGE_DIVIDER_FACTOR 2.0

// =====================================================
// Telemetry Configuration
// =====================================================

#define TELEMETRY_INTERVAL_MS 10000

// =====================================================
// Watchdog Configuration
// =====================================================

#define WATCHDOG_TIMEOUT_SECONDS 10

// =====================================================
// Local Storage
// =====================================================

#define TELEMETRY_FILE \
"/telemetry_queue.txt"

// =====================================================
// Logging Macros
// =====================================================

#define LOG_INFO(msg) \
Serial.println("[INFO] " + String(msg))

#define LOG_WARN(msg) \
Serial.println("[WARN] " + String(msg))

#define LOG_ERROR(msg) \
Serial.println("[ERROR] " + String(msg))

#define LOG_DEBUG(msg) \
Serial.println("[DEBUG] " + String(msg))

#endif