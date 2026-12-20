# DAY 3: WI-FI CONNECTION MANAGER

## 1. Objective

To develop a reliable Wi-Fi Connection Manager for the ESP32 that establishes wireless connectivity, monitors connection health, and automatically handles unexpected network disconnections.

## 2. Hardware and Software Requirements

### Hardware
- ESP32 Development Board
- USB cable
- Existing Wi-Fi network or mobile hotspot

### Software
- Arduino IDE
- ESP32 Arduino Core
- WiFi library

## 3. Methodology

### 3.1 Wi-Fi Configuration

The ESP32 was configured to operate in Station Mode using:

`WiFi.mode(WIFI_STA);`

In this mode, the ESP32 acts as a Wi-Fi station and connects to an existing wireless access point.

The network SSID and password were stored in a separate `secrets.h` file. This keeps sensitive credentials separate from the main application code.

### 3.2 Connection Establishment

The connection process was initiated using `WiFi.begin()` with the configured network credentials.

A maximum connection timeout of 15 seconds was implemented. If the ESP32 failed to connect within this period, the connection attempt was considered unsuccessful and the reconnection mechanism was activated.

### 3.3 Connection State Management

A state-based approach was implemented to manage the Wi-Fi connection.

The connection manager handles three primary states:

- **CONNECTING:** The ESP32 is attempting to establish a Wi-Fi connection.
- **CONNECTED:** A successful connection has been established.
- **DISCONNECTED:** The connection has been lost or could not be established.

This structure allows the system to respond to changes in connectivity without relying on long blocking delays.

### 3.4 Connection Monitoring

Once connected, the system periodically checks the Wi-Fi connection status.

A health check interval of 5 seconds was implemented to identify unexpected disconnections and initiate recovery when necessary.

### 3.5 Automatic Reconnection and Exponential Backoff

To improve reliability and avoid repeatedly attempting connections at very short intervals, an exponential backoff mechanism was implemented.

The delay between successive reconnection attempts increases progressively, with a maximum backoff period of 60 seconds.

This reduces unnecessary connection attempts while allowing the ESP32 to recover automatically when the network becomes available again.

### 3.6 Network Diagnostics

After establishing a successful connection, the ESP32 retrieves and displays important network information through the Serial Monitor.

The following parameters are monitored:

- **IP Address:** The local IP address assigned to the ESP32 by the network.
- **RSSI:** Received Signal Strength Indicator, used to assess Wi-Fi signal strength in dBm.
- **BSSID:** The MAC address of the connected wireless access point.
- **Channel:** The Wi-Fi channel currently being used by the access point.

These parameters help evaluate the network connection and assist in troubleshooting.

## 4. Testing and Verification

The implementation was tested using the ESP32 development board and Arduino IDE.

The following tests were conducted:

1. **Initial Connection:** Verified that the ESP32 successfully connected to the configured Wi-Fi network.
2. **Connection Timeout:** Implemented a 15-second timeout to handle unsuccessful connection attempts.
3. **Network Diagnostics:** Verified the display of IP address, RSSI, BSSID and channel after connection.
4. **Disconnection Handling:** Tested the system's response to loss of Wi-Fi connectivity.
5. **Automatic Reconnection:** Verified that the connection manager attempted to reconnect after disconnection.

## 5. Results

The Wi-Fi Connection Manager was successfully implemented and tested.

The ESP32 established a connection with the configured wireless network and retrieved the required network diagnostic information. The system also incorporated connection monitoring, timeout handling and automatic reconnection with exponential backoff.

## 6. Conclusion

The Day 3 implementation provides a reliable foundation for wireless communication in the NexForz Polyhouse IoT system.

By incorporating connection monitoring and automatic recovery mechanisms, the Wi-Fi Connection Manager helps maintain network availability and prepares the ESP32 for subsequent tasks involving time synchronization, sensor data acquisition and cloud communication.

