#include <Arduino.h>
#include <WiFi.h>
#include <ArduinoOTA.h>

#include "secrets.h"

// =========================
// OTA CONFIGURATION
// =========================

const char* OTA_HOSTNAME = "polyhouse-node-01";
const char* OTA_PASSWORD = "nexforz-ota-2026";


// =========================
// WIFI
// =========================

void connectWiFi() {

  Serial.print("Connecting to WiFi");

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);

  unsigned long startTime = millis();

  while (WiFi.status() != WL_CONNECTED &&
         millis() - startTime < 15000) {

    delay(500);
    Serial.print(".");
  }

  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {

    Serial.println("WiFi connected!");

    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());

    Serial.print("RSSI: ");
    Serial.print(WiFi.RSSI());
    Serial.println(" dBm");

  } else {

    Serial.println("WiFi connection failed.");
  }
}


// =========================
// OTA SETUP
// =========================

void setupOTA() {

  ArduinoOTA.setHostname(OTA_HOSTNAME);

  ArduinoOTA.setPassword(OTA_PASSWORD);


  ArduinoOTA.onStart([]() {

    Serial.println();
    Serial.println("OTA update started");

    // Stay awake during OTA.
  });


  ArduinoOTA.onEnd([]() {

    Serial.println();
    Serial.println("OTA update complete!");
  });


  ArduinoOTA.onProgress([](unsigned int progress,
                           unsigned int total) {

    Serial.printf(
      "OTA Progress: %u%%\r",
      (progress * 100) / total
    );
  });


  ArduinoOTA.onError([](ota_error_t error) {

    Serial.printf(
      "\nOTA Error[%u]: ",
      error
    );

    if (error == OTA_AUTH_ERROR) {
      Serial.println("Authentication Failed");
    }

    else if (error == OTA_BEGIN_ERROR) {
      Serial.println("Begin Failed");
    }

    else if (error == OTA_CONNECT_ERROR) {
      Serial.println("Connection Failed");
    }

    else if (error == OTA_RECEIVE_ERROR) {
      Serial.println("Receive Failed");
    }

    else if (error == OTA_END_ERROR) {
      Serial.println("End Failed");
    }
  });


  ArduinoOTA.begin();

  Serial.println("OTA ready!");

  Serial.print("Hostname: ");
  Serial.println(OTA_HOSTNAME);

  Serial.println("OTA password protection: ENABLED");
}


// =========================
// SETUP
// =========================

void setup() {

  Serial.begin(115200);

  delay(1000);

  Serial.println();
  Serial.println("==============================");
  Serial.println("     NEXFORZ - DAY 6");
  Serial.println("     OTA UPDATE MODULE");
  Serial.println("==============================");
  Serial.println();

  connectWiFi();

  if (WiFi.status() == WL_CONNECTED) {
    setupOTA();
  }
}


// =========================
// LOOP
// =========================

void loop() {

  // Must be called continuously.
  ArduinoOTA.handle();


  // Normal application code goes here.

  static unsigned long lastMessage = 0;

  if (millis() - lastMessage >= 5000) {

    lastMessage = millis();

    Serial.println("Node running normally...");
  }
}