# DAY 6: OVER-THE-AIR (OTA) FIRMWARE UPDATES

## 1. Objective

To implement Over-the-Air firmware updating on the ESP32, enabling wireless firmware uploads through an existing Wi-Fi network without requiring a physical USB connection for every subsequent update.

The implementation also considers firmware authentication, update monitoring, flash partition requirements and compatibility with future low-power operation.

## 2. Hardware and Software Requirements

### Hardware
- ESP32 Development Board
- USB cable
- Computer with Wi-Fi connectivity

### Software
- Arduino IDE
- ESP32 Arduino Core
- WiFi library
- ArduinoOTA library

## 3. Methodology

### 3.1 Wi-Fi Connectivity

The ESP32 was configured to operate in Wi-Fi Station Mode using the `WiFi.h` library.

The device first establishes a connection with an existing wireless network. This connection is necessary for communicating with the computer and receiving firmware updates over the network.

### 3.2 OTA Service Configuration

The ArduinoOTA library was integrated into the ESP32 application to enable wireless firmware updates.

The OTA service was configured with the following parameters:

- **Hostname:** `polyhouse-node-01`
- **Authentication:** Password-protected access.
- **Initialisation:** `ArduinoOTA.begin()`

The hostname allows the ESP32 to be identified when available network upload ports are discovered through the Arduino IDE.

A password was configured to restrict access to the OTA update mechanism.

### 3.3 OTA Event Handling

Event handlers were implemented to monitor different stages of the firmware update process.

The following callbacks were configured:

- **onStart():** Triggered when an OTA update begins.
- **onEnd():** Triggered when the update completes.
- **onProgress():** Reports the progress of the firmware transfer.
- **onError():** Handles errors encountered during the update process.

These handlers provide feedback through the Serial Monitor and help monitor the status of firmware updates.

### 3.4 Initial Firmware Upload through USB

The first upload of the OTA-enabled firmware was performed using a physical USB connection through the Arduino IDE.

After the firmware was uploaded, the ESP32 connected to the configured Wi-Fi network and initialised the OTA service.

The Serial Monitor was used to verify:

- Successful Wi-Fi connectivity.
- Assigned IP address.
- Device hostname.
- OTA service readiness.
- Password protection status.

### 3.5 Wireless Firmware Upload

After initialising the OTA service, the ESP32 could be discovered through the network ports available in the Arduino IDE.

The intended wireless update procedure was:

1. Ensure that the computer and ESP32 are connected to the same Wi-Fi network.
2. Open the Arduino IDE.
3. Select the ESP32 Network Port corresponding to the configured hostname.
4. Initiate the firmware upload.
5. Monitor the upload process and verify successful completion.

Once configured, subsequent firmware updates can be performed without physically connecting the ESP32 to the computer through USB.

### 3.6 OTA Partition Requirements

The ESP32 flash memory must use a partition scheme that supports OTA updates.

An OTA-compatible partition layout generally provides two application slots, commonly referred to as `ota_0` and `ota_1`, along with OTA metadata storage.

This allows new firmware to be written to an alternate application partition while retaining the currently running firmware.

Automatic rollback is a separate feature requiring appropriate ESP-IDF bootloader configuration and application health validation. It should not be assumed to be enabled merely because an OTA-compatible partition layout is selected.

### 3.7 Firmware Security

Password protection was incorporated as an initial access-control measure for OTA updates.

However, password protection alone does not guarantee firmware authenticity or protection against malicious updates.

Potential risks include:

- Unauthorised access to the OTA service.
- Compromise of OTA credentials.
- Tampering with unsigned firmware images.
- Installation of incompatible or malicious firmware.

For production deployment, additional security measures should include:

- Firmware signing and signature verification.
- Secure credential storage and management.
- Device authentication.
- Encrypted communication.
- Firmware validation and rollback mechanisms.

### 3.8 Deep Sleep Compatibility

The implementation also considered the relationship between OTA functionality and the proposed low-power operating mode of the ESP32.

The intended operating sequence is:

1. Wake the ESP32.
2. Establish Wi-Fi connectivity.
3. Acquire sensor measurements.
4. Transmit collected data.
5. Allow OTA operations to complete.
6. Enter deep sleep for approximately 55 seconds.

Since Wi-Fi and OTA services cannot remain active during deep sleep, firmware updates must be completed before the device enters its sleep state.

Timer-based wake-up functionality can be configured using the ESP32 deep sleep API:

`esp_sleep_enable_timer_wakeup()`

Full integration of the deep sleep cycle is planned for a later development stage.

## 4. Testing and Verification

The OTA-enabled firmware was prepared and uploaded to the ESP32 through the Arduino IDE.

The following aspects were addressed during testing:

1. Initial firmware upload through USB.
2. Wi-Fi connection establishment.
3. OTA service initialisation.
4. Hostname configuration.
5. Password-protected OTA access.
6. ESP32 discovery through the Arduino IDE Network Port.
7. Wireless firmware upload procedure.

The Serial Monitor was used to inspect the Wi-Fi connection details and OTA readiness messages.

## 5. Results

The ArduinoOTA service was integrated into the ESP32 firmware with hostname configuration, password protection and event handling.

Following the initial USB upload, the ESP32 successfully connected to the configured Wi-Fi network and reported OTA readiness.

Wireless firmware uploading was subsequently attempted through the Arduino IDE Network Port.

## 6. Conclusion

The Day 6 implementation introduces Over-the-Air firmware updating into the NexForz Polyhouse IoT system.

By enabling wireless firmware maintenance, the OTA mechanism reduces dependence on physical access to individual ESP32 nodes and provides a foundation for managing deployed IoT devices.

The implementation also establishes important considerations for firmware security, update reliability and compatibility with future low-power operating modes.
