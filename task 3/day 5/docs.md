DAY 5: TEMPERATURE AND HUMIDITY SENSING

1. Objective

To interface a digital temperature and humidity sensor with the ESP32, acquire environmental measurements, detect invalid readings and process the acquired data into structured output for the NexForz Polyhouse IoT system.

2. Hardware and Software Requirements

Hardware

ESP32 Development Board

DHT11 Temperature and Humidity Sensor Module (3-pin)

Jumper wires

USB cable

Software

Arduino IDE

ESP32 Arduino Core

DHT sensor library

3. Methodology

3.1 Sensor Interfacing

A DHT11 digital temperature and humidity sensor module was interfaced with the ESP32 development board.

The sensor communicates with the microcontroller using a single-wire digital communication protocol.

The following pin configuration was used:

Sensor Pin

ESP32 Connection

VCC

3.3V

DATA / OUT

GPIO 4

GND

GND

The DHT sensor library was used to simplify sensor initialisation and data acquisition.

Note: The initial task specification mentioned a DHT22 sensor. However, the physical sensor available for implementation was a 3-pin DHT11 module. The code was modified to use the DHT11 sensor configuration.

3.2 Sensor Initialisation

The sensor was initialised by specifying its data pin and sensor type.

The configuration used was:

Data pin: GPIO 4

Sensor type: DHT11

The ESP32 periodically communicates with the sensor to retrieve environmental measurements.

3.3 Temperature and Humidity Acquisition

The sensor provides two primary measurements:

Temperature in degrees Celsius (°C).

Relative humidity in percentage (%).

The acquired readings are stored for further validation and processing.

A minimum interval of approximately two seconds was maintained between reading cycles to accommodate the DHT11 sensor's sampling requirements.

3.4 Invalid Reading Detection

Sensor communication failures can result in invalid readings.

To prevent such values from being processed as genuine measurements, the implementation uses the isnan() function to identify invalid temperature and humidity values.

Separate validity flags are maintained for the two measurements, allowing each reading to be evaluated independently.

3.5 Retry Mechanism

A retry mechanism was incorporated to improve the reliability of sensor data acquisition.

The system allows up to three reading attempts when obtaining sensor measurements.

If a reading attempt returns an invalid value, the system attempts to acquire another reading while respecting the minimum interval required by the sensor.

This helps reduce the impact of temporary communication failures.

3.6 Data Filtering

A median-based filtering mechanism was implemented to reduce the influence of irregular sensor readings.

The filtering approach depends on the number of valid samples obtained:

Three valid samples: The median of the three values is selected.

Two valid samples: The average of the two values is calculated.

One valid sample: The available value is retained.

No valid samples: The measurement is marked invalid.

This provides a basic level of data processing before the readings are passed to subsequent modules.

3.7 Structured Data Representation

The acquired measurements are organised using a SensorBundle structure.

The structure stores:

Temperature value.

Humidity value.

Temperature validity status.

Humidity validity status.

The processed data is formatted into JSON and displayed through the Serial Monitor.

JSON provides a structured and readable representation of the measurements and makes the output suitable for future integration with communication protocols, cloud platforms and data logging systems.

4. Testing and Verification

The implementation was tested using the ESP32 development board and the connected DHT11 sensor module.

The following tests were performed:

Sensor Initialisation: Verified that the ESP32 could initialise the DHT11 sensor.

Temperature Acquisition: Verified the retrieval of temperature measurements.

Humidity Acquisition: Verified the retrieval of relative humidity measurements.

Invalid Reading Detection: Checked the handling of invalid sensor values.

Retry Handling: Implemented up to three reading attempts.

Data Filtering: Verified the processing of available valid samples.

JSON Output: Checked the structured representation of the acquired measurements through the Serial Monitor.

5. Results

The temperature and humidity sensing module was successfully implemented using the DHT11 sensor.

The ESP32 was able to retrieve environmental measurements and generate structured JSON output.

Invalid reading detection, multiple reading attempts and median-based filtering were incorporated to improve the reliability of sensor data acquisition.

6. Conclusion

The Day 5 implementation establishes the environmental sensing component of the NexForz Polyhouse IoT system.
