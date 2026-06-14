#ifndef __SONAR__
#define __SONAR__

#include <Arduino.h>

class Sonar {
  private:
    int triggerPin;
    int echoPin;
    float soundSpeedMetersPerSecond; 
  public:
    Sonar(int trig, int echo);
    float getDistanceCM();
};

#endif
