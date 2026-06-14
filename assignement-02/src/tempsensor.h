#ifndef TEMPSENSOR_H
#define TEMPSENSOR_H

#include <Arduino.h>

class TempSensor {
    int pin;
public:
    TempSensor(int p);
    float readCelsius();
};

#endif
