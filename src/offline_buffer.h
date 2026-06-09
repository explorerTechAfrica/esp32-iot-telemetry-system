#ifndef OFFLINE_BUFFER_H
#define OFFLINE_BUFFER_H

#include <Arduino.h>

// =====================================================
// Function Prototypes
// =====================================================

void saveTelemetry(String payload);

void resendBufferedTelemetry();

bool hasBufferedTelemetry();

#endif