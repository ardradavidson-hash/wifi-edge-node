#ifndef TIMESERVICE_H
#define TIMESERVICE_H

#include <Arduino.h>
#include <time.h>

class TimeService {
public:

  void begin() {
    // IST = UTC + 5 hours 30 minutes
    configTime(
      19800,              // IST offset in seconds
      0,                  // No daylight saving time
      "time.nist.gov",
      "pool.ntp.org"
    );
  }

  bool sync(unsigned long timeoutMs = 10000) {

    unsigned long start = millis();
    struct tm timeinfo;

    while (millis() - start < timeoutMs) {

      if (getLocalTime(&timeinfo, 1000)) {
        Serial.println("NTP time synchronized!");
        return true;
      }

      Serial.println("Waiting for NTP time...");
    }

    Serial.println("NTP synchronization failed.");
    return false;
  }

  bool isSynced() {
    time_t now = time(nullptr);

    // Valid Unix epoch should be well beyond 1970
    return now > 1700000000;
  }

  // Returns UTC time
  String utcTime() {

    time_t now = time(nullptr);
    struct tm timeinfo;

    gmtime_r(&now, &timeinfo);

    char buffer[25];

    strftime(
      buffer,
      sizeof(buffer),
      "%Y-%m-%d %H:%M:%S",
      &timeinfo
    );

    return String(buffer);
  }

  // Returns IST time
  String istTime() {

    struct tm timeinfo;

    if (!getLocalTime(&timeinfo, 1000)) {
      return "";
    }

    char buffer[25];

    strftime(
      buffer,
      sizeof(buffer),
      "%Y-%m-%d %H:%M:%S",
      &timeinfo
    );

    return String(buffer);
  }

  // Returns ISO-8601 timestamp in IST
  String isoTimestamp() {

    struct tm timeinfo;

    if (!getLocalTime(&timeinfo, 1000)) {
      return "";
    }

    char buffer[30];

    strftime(
      buffer,
      sizeof(buffer),
      "%Y-%m-%dT%H:%M:%S",
      &timeinfo
    );

    return String(buffer) + "+05:30";
  }
};

#endif
