#include "wifi_manager.h"
#include "config.h"

// =====================================================
// Connect to WiFi
// =====================================================

void connectWiFi()
{
    LOG_INFO("Connecting to WiFi...");

    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    int retryCount = 0;

    while (WiFi.status() != WL_CONNECTED)
    {
        delay(1000);

        Serial.print(".");

        retryCount++;

        if (retryCount >= 20)
        {
            LOG_WARN("WiFi connection timeout.");
            break;
        }
    }

    if (WiFi.status() == WL_CONNECTED)
    {
        Serial.println();

        LOG_INFO("WiFi Connected Successfully");
        LOG_INFO("IP Address: " + WiFi.localIP().toString());
    }
    else
    {
        LOG_ERROR("Failed to connect to WiFi");
    }
}

// =====================================================
// Check WiFi Status
// =====================================================

bool isWiFiConnected()
{
    return WiFi.status() == WL_CONNECTED;
}

// =====================================================
// Reconnect WiFi
// =====================================================

void reconnectWiFi()
{
    if (WiFi.status() == WL_CONNECTED)
    {
        return;
    }

    LOG_WARN("WiFi disconnected. Reconnecting...");

    WiFi.disconnect(true);
    delay(1000);

    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    unsigned long startAttemptTime = millis();

    while (WiFi.status() != WL_CONNECTED &&
           millis() - startAttemptTime < 10000)
    {
        delay(500);
        Serial.print(".");
    }

    Serial.println();

    if (WiFi.status() == WL_CONNECTED)
    {
        LOG_INFO("WiFi Reconnected");
        LOG_INFO("IP Address: " + WiFi.localIP().toString());
    }
    else
    {
        LOG_ERROR("WiFi Reconnection Failed");
    }
}

// =====================================================
// Get Device IP Address
// =====================================================

String getIPAddress()
{
    if (WiFi.status() == WL_CONNECTED)
    {
        return WiFi.localIP().toString();
    }

    return "0.0.0.0";
}