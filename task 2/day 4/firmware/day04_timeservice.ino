#include <WiFi.h>
#include "secrets.h"
#include "TimeService.h"

TimeService timeService;

void setup() {

  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println("===== NEXFORZ DAY 4 =====");
  Serial.println();

  // -------------------------
  // Wi-Fi
  // -------------------------

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);

  Serial.print("Connecting to Wi-Fi");

  unsigned long start = millis();

  while (WiFi.status() != WL_CONNECTED &&
         millis() - start < 15000) {

    delay(500);
    Serial.print(".");
  }

  Serial.println();

  if (WiFi.status() != WL_CONNECTED) {

    Serial.println("Wi-Fi connection failed.");
    return;
  }

  Serial.println("Wi-Fi connected!");

  Serial.print("IP: ");
  Serial.println(WiFi.localIP());

  Serial.println();

  // -------------------------
  // NTP
  // -------------------------

  timeService.begin();

  if (timeService.sync()) {

    Serial.println();
    Serial.println("Time synchronization successful!");
    Serial.println();

    Serial.print("Timestamp: ");
    Serial.println(timeService.isoTimestamp());

    Serial.print("UTC Time:  ");
    Serial.println(timeService.utcTime());

    Serial.print("IST Time:  ");
    Serial.println(timeService.istTime());

    Serial.println();
  }
  else {

    Serial.println();
    Serial.println("Time synchronization failed.");
  }
}

void loop() {

  if (timeService.isSynced()) {

    Serial.print("Timestamp: ");
    Serial.println(timeService.isoTimestamp());

    Serial.print("UTC Time:  ");
    Serial.println(timeService.utcTime());

    Serial.print("IST Time:  ");
    Serial.println(timeService.istTime());

    Serial.println();
  }
  else {

    Serial.println("Time not synchronized.");
  }

  delay(5000);
}
