# ESP32 Smart Telemetry Device

## A production-oriented ESP32 telemetry system built with PlatformIO, MQTT, FreeRTOS, offline buffering, and watchdog fault recovery.
### Fuelmetrics Embedded System Developer Take-Home Assignment

## Overview

This project implements an IoT-enabled telemetry system using the ESP32 microcontroller and DHT sensor for environmental monitoring.

The system collects telemetry data, transmits readings via MQTT to a HiveMQ broker, supports offline buffering for unreliable network conditions, and implements fault recovery using watchdog monitoring.

The architecture emphasizes modularity, reliability, scalability, and maintainability for real-world embedded deployments.

---

## Features

### Telemetry Monitoring

* Temperature monitoring
* Humidity monitoring
* Battery voltage monitoring

### Connectivity

* Wi-Fi management with automatic reconnection
* MQTT communication via HiveMQ public broker
* JSON telemetry payload formatting

### Reliability

* Offline telemetry buffering using LittleFS
* Automatic resend of cached telemetry
* Watchdog timer recovery
* Fault-tolerant reconnection strategy

### Architecture

* Modular component-based implementation
* FreeRTOS task separation
* Configurable telemetry interval
* Extensible command handling framework

---

## System Architecture

### Modules

#### `main.cpp`

Application entry point and task orchestration.

#### `wifi_manager`

Responsible for:

* Wi-Fi connection
* Reconnection handling
* Network state monitoring

#### `mqtt_manager`

Responsible for:

* MQTT initialization
* Publishing telemetry
* Device registration
* Subscription management

#### `sensor_manager`

Responsible for:

* DHT sensor initialization
* Temperature readings
* Humidity readings
* Battery monitoring

#### `offline_buffer`

Responsible for:

* Local telemetry storage
* Queue persistence
* Offline recovery

#### `command_handler`

Responsible for:

* Processing incoming commands
* Runtime configuration handling

#### `watchdog_manager`

Responsible for:

* Fault recovery
* Device health supervision

---

## MQTT Topics

### Telemetry

```text
fuelmetrics/chicken_pen_1/telemetry
```

### Commands

```text
fuelmetrics/chicken_pen_1/cmd
```

### Device Registration

```text
fuelmetrics/chicken_pen_1/register
```

---

## Example Telemetry Payload

```json
{
  "deviceId": "chicken_pen_1",
  "temperature": 28.4,
  "humidity": 71.2,
  "batteryVoltage": 4.11,
  "timestamp": 1717882341
}
```

---

## Hardware Requirements

* ESP32 Dev Module
* DHT11/DHT22 sensor
* USB cable
* Wi-Fi access

---

## Pin Configuration

  Component     ESP32 Pin 
  
  DHT Data      GPIO 4    
  Battery ADC   GPIO 34   

---

## Build Instructions

### Install PlatformIO

Install PlatformIO extension in VS Code.

### Clone/Open Project

Open the project folder in VS Code.

### Configure Wi-Fi

Update:

```cpp
#define WIFI_SSID "YOUR_WIFI"
#define WIFI_PASSWORD "YOUR_PASSWORD"
```

### Build

```bash
python -m platformio run
```

### Upload

```bash
python -m platformio run --target upload
```

### Monitor Logs

```bash
python -m platformio device monitor
```

---

## Design Considerations

The system was designed with reliability as a primary objective. Since IoT deployments frequently encounter unstable connectivity, offline buffering and automatic recovery mechanisms were implemented.

The modular structure enables independent maintenance, testing, and future expansion without affecting the entire system.

---

## Future Enhancements

* OTA firmware updates
* TLS-secured MQTT
* Multi-sensor support
* Edge analytics
* Remote configuration management

---

## Author

**Fagbohun Oluwatobi**
Embedded Systems & IoT Engineer
