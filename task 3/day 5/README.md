# Day 5: Temperature and Humidity Sensing

## Overview

This module implements environmental temperature and humidity monitoring using a DHT11 digital sensor interfaced with the ESP32 development board.

The acquired measurements are processed, validated and formatted into structured JSON output for further integration with the NexForz Polyhouse IoT system.

## Features

- Digital temperature and humidity sensing.
- DHT11 sensor interfacing with ESP32.
- Sensor initialisation and periodic data acquisition.
- Invalid reading detection using `isnan()`.
- Up to three reading attempts.
- Median-based filtering of valid samples.
- Separate validity flags for temperature and humidity.
- Structured JSON output through the Serial Monitor.
- Minimum 2-second interval between sensor reading cycles.

## Hardware and Software

**Hardware:**
- ESP32 Development Board
- DHT11 Temperature and Humidity Sensor Module (3-pin)
- Jumper wires

**Software:**
- Arduino IDE
- ESP32 Arduino Core
- DHT sensor library

## Pin Configuration

| DHT11 Pin | ESP32 Pin |
|---|---|
| VCC | 3.3V |
| DATA / OUT | GPIO 4 |
| GND | GND |

## Data Processing

The sensor readings are checked for validity before being processed.

The implementation uses the following filtering approach:

- Three valid samples: Median value.
- Two valid samples: Average value.
- One valid sample: Retain the available reading.
- No valid samples: Mark the measurement as invalid.

The processed measurements are organised using a `SensorBundle` structure and formatted as JSON.

## Testing

The implementation was tested by:

1. Interfacing the DHT11 sensor with the ESP32.
2. Verifying temperature and humidity readings.
3. Checking invalid reading detection.
4. Testing multiple reading attempts.
5. Verifying sample filtering.
6. Observing structured JSON output through the Serial Monitor.

## Expected Outcome

The ESP32 successfully acquires temperature and humidity measurements, validates sensor data and generates structured JSON output suitable for subsequent processing and transmission.

## Hardware Note

The original task specification referred to a DHT22 sensor. However, the available hardware used for this implementation was a DHT11 module, and the software was configured accordingly.
