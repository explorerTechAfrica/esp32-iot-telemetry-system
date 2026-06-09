#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H

#include <WiFi.h>

// =====================================================
// Function Prototypes
// =====================================================

void connectWiFi();
bool isWiFiConnected();
void reconnectWiFi();
String getIPAddress();

#endif