#ifndef PIRSENSOR_H
#define PIRSENSOR_H

#include <Arduino.h>

class PirSensor {
    int pin;
public:
    PirSensor(int p);
    void begin();
    bool detect();
};

#endif
