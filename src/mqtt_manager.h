#ifndef MQTT_MANAGER_H
#define MQTT_MANAGER_H

#include <Arduino.h>
#include <PubSubClient.h>

// =====================================================
// Function Prototypes
// =====================================================

void setupMQTT();

void maintainMQTTConnection();
void mqttLoop();

bool isMQTTConnected();

bool publishTelemetry(String payload);

void registerDevice();
void publishDeviceRegistration();

void mqttCallback(char* topic, byte* payload, unsigned int length);

#endif


