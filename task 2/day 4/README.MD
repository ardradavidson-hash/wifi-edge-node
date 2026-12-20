# Day 4: NTP Time Service

## Overview

This module implements Network Time Protocol (NTP) synchronisation on the ESP32 to obtain accurate time over the internet for the NexForz Polyhouse IoT system.

The system retrieves time from an NTP server, applies the Indian Standard Time (IST) offset, and generates timestamps in ISO 8601 format.

## Features

- NTP-based time synchronisation.
- Synchronisation using `time.nist.gov` and `pool.ntp.org`.
- IST timezone configuration (UTC +05:30).
- Time synchronisation verification using `getLocalTime()`.
- 10-second synchronisation timeout.
- UTC and IST time retrieval.
- ISO 8601 timestamp generation.
- Synchronisation status monitoring.

## Hardware and Software

**Hardware:**
- ESP32 Development Board
- Wi-Fi network access

**Software:**
- Arduino IDE
- ESP32 Arduino Core
- WiFi library
- Time library

## Configuration

The ESP32 must establish a Wi-Fi connection before attempting NTP synchronisation.

The timezone is configured using an offset of 19,800 seconds (UTC +05:30).

## Testing

The implementation was tested by:
1. Establishing Wi-Fi connectivity.
2. Requesting time synchronisation from an NTP server.
3. Verifying successful synchronisation.
4. Checking UTC and IST time outputs.
5. Verifying the ISO 8601 timestamp format.

## Expected Outcome

The ESP32 successfully synchronises its clock with an NTP server and provides accurate IST-based timestamps for use in subsequent IoT operations.

