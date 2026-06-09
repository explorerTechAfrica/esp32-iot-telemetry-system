#ifndef SENSOR_MANAGER_H
#define SENSOR_MANAGER_H

#include <Arduino.h>

// =====================================================
// Function Prototypes
// =====================================================

void initSensor();

float readTemperature();
float readHumidity();
float getBatteryVoltage();

String buildTelemetryPayload(
    const char* deviceId,
    float temperature,
    float humidity,
    float batteryVoltage
);

#endif