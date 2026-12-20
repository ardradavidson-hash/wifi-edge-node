# Day 6: Over-the-Air (OTA) Firmware Updates

## Overview

This module implements Over-the-Air (OTA) firmware updating on the ESP32 for the NexForz Polyhouse IoT system.

OTA enables firmware to be uploaded wirelessly through an existing Wi-Fi network, eliminating the need for a physical USB connection for subsequent updates.

## Features

- Wireless firmware updating using the ArduinoOTA library.
- Wi-Fi connectivity in Station Mode.
- Configurable device hostname: `polyhouse-node-01`.
- Password-protected OTA access.
- OTA event handling for update start, completion, progress and errors.
- Serial Monitor feedback during OTA operations.
- Consideration of OTA-compatible flash partition layouts.
- Deep sleep compatibility considerations.

## Hardware and Software

**Hardware:**
- ESP32 Development Board
- Computer with Wi-Fi connectivity
- USB cable for initial firmware upload

**Software:**
- Arduino IDE
- ESP32 Arduino Core
- WiFi library
- ArduinoOTA library

## OTA Configuration

| Parameter | Configuration |
|---|---|
| Hostname | `polyhouse-node-01` |
| Authentication | Password protected |
| Initial upload | USB |
| Subsequent uploads | Wi-Fi Network Port |
| Serial baud rate | 115200 |

The OTA service is initialised using `ArduinoOTA.begin()` and must be continuously serviced using `ArduinoOTA.handle()` in the main program loop.

## Testing

The implementation involved:

1. Uploading the OTA-enabled firmware through USB.
2. Establishing Wi-Fi connectivity.
3. Verifying OTA service initialisation.
4. Configuring the device hostname and password protection.
5. Discovering the ESP32 through the Arduino IDE Network Port.
6. Attempting subsequent firmware uploads wirelessly.

## Security Considerations

Password protection restricts unauthorised access to the OTA service. However, production deployment requires additional measures such as signed firmware, signature verification, secure credential management and firmware validation.

## Low-Power Operation

OTA updates must be completed before the ESP32 enters deep sleep. The proposed operating cycle allows the device to wake, collect and transmit data, handle OTA operations and subsequently enter deep sleep.

## Expected Outcome

An OTA-capable ESP32 node that can receive firmware updates over Wi-Fi after its initial USB-based firmware installation.
