#ifndef SONAR_H
#define SONAR_H

#include <Arduino.h>

class Sonar {
    int trig, echo;
public:
    Sonar(int t, int e);
    void  begin();
    float readCM();
};

#endif
