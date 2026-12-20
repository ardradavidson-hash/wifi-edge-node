# Day 3: Wi-Fi Connection Manager

## Overview
This module establishes and maintains Wi-Fi connectivity for the NexForz Polyhouse IoT system using an ESP32 development board.

The Wi-Fi Connection Manager is designed to handle connection failures, monitor network availability, and automatically attempt reconnection without blocking the main program execution.

## Features
- Wi-Fi Station Mode (`WIFI_STA`) for connecting to an existing wireless network.
- Wi-Fi credentials stored separately in `secrets.h`.
- 15-second connection timeout.
- Automatic connection status monitoring.
- Periodic health checks every 5 seconds.
- Exponential backoff for reconnection attempts, capped at 60 seconds.
- Network diagnostics after successful connection.

## Network Diagnostics
Upon successful connection, the system records:
- IP Address
- Wi-Fi Signal Strength (RSSI)
- BSSID
- Wi-Fi Channel

## Hardware and Software
**Hardware:**
- ESP32 Development Board
- USB cable
- Wi-Fi network / hotspot

**Software:**
- Arduino IDE
- ESP32 Arduino Core
- WiFi library

## Configuration
Create a `secrets.h` file in the same directory as the Arduino sketch and define your Wi-Fi credentials there.

Do not upload real Wi-Fi credentials to a public repository.

## Testing
The module was tested by:
1. Connecting the ESP32 to an available Wi-Fi network.
2. Verifying the connection and network details through the Serial Monitor.
3. Testing disconnection and automatic reconnection behaviour.

## Expected Outcome
The ESP32 successfully connects to the configured Wi-Fi network, monitors its connection status, and attempts automatic reconnection when connectivity is lost.

