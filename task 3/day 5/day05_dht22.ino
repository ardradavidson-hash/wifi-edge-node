#include <Arduino.h>
#include <DHT.h>
#include <math.h>

// =========================
// DHT SENSOR CONFIGURATION
// =========================

#define DHT_PIN 4
#define DHT_TYPE DHT11

DHT dht(DHT_PIN, DHT_TYPE);


// =========================
// SENSOR BUNDLE
// =========================

struct SensorBundle {
  float temperature;
  float humidity;

  bool temperatureValid;
  bool humidityValid;
  bool overallValid;
};


// =========================
// TIMING
// =========================

const unsigned long READ_INTERVAL = 2000;

const int MAX_RETRIES = 3;

unsigned long lastReadTime = 0;


// =========================
// MEDIAN OF 3
// =========================

float median3(float a, float b, float c) {

  if ((a <= b && b <= c) || (c <= b && b <= a)) {
    return b;
  }

  if ((b <= a && a <= c) || (c <= a && a <= b)) {
    return a;
  }

  return c;
}


// =========================
// READ DHT11
// =========================

bool readDHT(SensorBundle &reading) {

  float temperatures[3];
  float humidities[3];

  int validSamples = 0;


  for (int attempt = 0; attempt < MAX_RETRIES; attempt++) {

    float temperature = dht.readTemperature();
    float humidity = dht.readHumidity();


    // Check for invalid / NaN reading
    if (!isnan(temperature) && !isnan(humidity)) {

      temperatures[validSamples] = temperature;
      humidities[validSamples] = humidity;

      validSamples++;

      Serial.print("Valid DHT11 sample ");
      Serial.print(validSamples);
      Serial.println("/3");


      // We have enough samples for median filtering
      if (validSamples == 3) {
        break;
      }

    }
    else {

      Serial.print("DHT11 read failed. Attempt ");
      Serial.print(attempt + 1);
      Serial.println("/3");
    }


    // Give DHT11 time before another reading
    delay(2000);
  }


  // =========================
  // NO VALID SAMPLES
  // =========================

  if (validSamples == 0) {

    reading.temperature = NAN;
    reading.humidity = NAN;

    reading.temperatureValid = false;
    reading.humidityValid = false;
    reading.overallValid = false;

    return false;
  }


  // =========================
  // PROCESS VALID SAMPLES
  // =========================

  if (validSamples == 1) {

    reading.temperature = temperatures[0];
    reading.humidity = humidities[0];

  }

  else if (validSamples == 2) {

    // If only two samples are available,
    // use their average.

    reading.temperature =
      (temperatures[0] + temperatures[1]) / 2.0;

    reading.humidity =
      (humidities[0] + humidities[1]) / 2.0;

  }

  else {

    // Three samples available:
    // apply median filter.

    reading.temperature =
      median3(
        temperatures[0],
        temperatures[1],
        temperatures[2]
      );

    reading.humidity =
      median3(
        humidities[0],
        humidities[1],
        humidities[2]
      );
  }


  // =========================
  // VALIDITY FLAGS
  // =========================

  reading.temperatureValid = true;
  reading.humidityValid = true;
  reading.overallValid = true;

  return true;
}


// =========================
// SETUP
// =========================

void setup() {

  Serial.begin(115200);

  delay(1000);

  Serial.println();
  Serial.println("================================");
  Serial.println("       NEXFORZ - DAY 5");
  Serial.println("       DHT11 SENSOR MODULE");
  Serial.println("================================");
  Serial.println();

  dht.begin();

  // DHT11 startup time
  delay(2000);
}


// =========================
// MAIN LOOP
// =========================

void loop() {

  if (millis() - lastReadTime >= READ_INTERVAL) {

    lastReadTime = millis();


    SensorBundle reading;

    bool success = readDHT(reading);


    // =========================
    // SUCCESS
    // =========================

    if (success) {

      Serial.print("{");

      Serial.print("\"temperature\":");
      Serial.print(reading.temperature, 2);

      Serial.print(",\"humidity\":");
      Serial.print(reading.humidity, 2);

      Serial.print(",\"temperatureValid\":");
      Serial.print(
        reading.temperatureValid ? "true" : "false"
      );

      Serial.print(",\"humidityValid\":");
      Serial.print(
        reading.humidityValid ? "true" : "false"
      );

      Serial.print(",\"overallValid\":");
      Serial.print(
        reading.overallValid ? "true" : "false"
      );

      Serial.println("}");
    }


    // =========================
    // FAILURE
    // =========================

    else {

      Serial.println(
        "{\"temperature\":null,"
        "\"humidity\":null,"
        "\"temperatureValid\":false,"
        "\"humidityValid\":false,"
        "\"overallValid\":false}"
      );
    }
  }
}