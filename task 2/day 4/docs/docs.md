# DAY 4: NTP TIME SERVICE

## 1. Objective

To implement an NTP-based Time Service on the ESP32 that retrieves accurate network time, converts it to Indian Standard Time (IST), and generates standardised timestamps for the NexForz Polyhouse IoT system.

## 2. Hardware and Software Requirements

### Hardware
- ESP32 Development Board
- USB cable
- Wi-Fi network access

### Software
- Arduino IDE
- ESP32 Arduino Core
- WiFi library
- Time library

## 3. Methodology

### 3.1 Network Time Protocol (NTP)

Network Time Protocol (NTP) is used to synchronise the ESP32's internal system clock with an external time server over the internet.

The ESP32 retrieves time information from the configured NTP servers:
- `time.nist.gov`
- `pool.ntp.org`

This eliminates the need for manual time configuration and allows the system to maintain a consistent time reference.

### 3.2 Timezone Configuration

The system was configured to use Indian Standard Time (IST), which is 5 hours and 30 minutes ahead of Coordinated Universal Time (UTC).

The timezone offset was configured using:

`configTime(19800, 0, "time.nist.gov", "pool.ntp.org");`

Here:
- `19800` represents the IST offset in seconds.
- `0` represents the daylight saving time offset.
- The remaining parameters specify the NTP servers.

### 3.3 Time Synchronisation Verification

The `getLocalTime()` function was used to retrieve the current system time and verify whether synchronisation had been completed.

A maximum waiting period of 10 seconds was implemented to prevent the system from waiting indefinitely for NTP synchronisation.

The synchronisation status was maintained using the `isSynced()` functionality.

### 3.4 UTC and IST Time Retrieval

The Time Service provides separate methods for retrieving time information:

- `utcTime()` retrieves the UTC time.
- `istTime()` retrieves the local Indian Standard Time.
- `isSynced()` checks whether time synchronisation has been established.

These methods allow other modules to access the time information without directly handling NTP configuration.

### 3.5 ISO 8601 Timestamp Generation

The system generates timestamps using the ISO 8601 standard.

The format used is:

`YYYY-MM-DDTHH:MM:SS+05:30`

Example:

`2026-12-20T14:30:00+05:30`

The timestamp includes the date, time and IST timezone offset, making it suitable for recording sensor readings and associating data with specific collection times.

### 3.6 Synchronisation Failure Handling

A 10-second timeout was incorporated to handle situations where NTP synchronisation could not be completed.

If synchronisation fails within the specified period, the system identifies the failure rather than treating an unavailable or invalid clock value as a valid timestamp.

## 4. Testing and Verification

The implementation was tested using the ESP32 development board after establishing Wi-Fi connectivity.

The following tests were conducted:

1. **NTP Synchronisation:** Verified that the ESP32 could retrieve time from the configured NTP servers.
2. **Timezone Verification:** Checked that the displayed local time reflected the UTC +05:30 offset.
3. **UTC and IST Retrieval:** Verified the output of the respective time retrieval functions.
4. **ISO 8601 Formatting:** Checked the generated timestamp for the required date, time and timezone format.
5. **Timeout Handling:** Implemented a maximum synchronisation waiting period of 10 seconds.

## 5. Results

The NTP Time Service was implemented to synchronise the ESP32 clock with external NTP servers.

The system was configured to provide IST-based time information, verify synchronisation status, and generate ISO 8601 formatted timestamps.

## 6. Conclusion

The Day 4 implementation establishes a reliable time reference for the NexForz Polyhouse IoT system.

Accurate timestamps are essential for recording sensor measurements, tracking system events and maintaining chronological consistency in future data logging and cloud communication modules.


