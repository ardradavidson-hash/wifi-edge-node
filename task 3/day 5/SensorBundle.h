#ifndef SENSORBUNDLE_H
#define SENSORBUNDLE_H

#include <Arduino.h>

struct SensorBundle {

  float temperature;
  float humidity;

  bool temperatureValid;
  bool humidityValid;

  bool overallValid;
};

#endif