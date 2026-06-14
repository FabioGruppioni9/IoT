#include "sonar.h"

Sonar::Sonar(int trig, int echo) : triggerPin(trig), echoPin(echo) {
  pinMode(triggerPin, OUTPUT);
  pinMode(echoPin, INPUT);
  const float roomTemperatureCelsius = 20.0;
  soundSpeedMetersPerSecond = 331.5 + 0.6 * roomTemperatureCelsius; 
}

float Sonar::getDistanceCM() {
  digitalWrite(triggerPin, LOW);
  delayMicroseconds(3);
  digitalWrite(triggerPin, HIGH);
  delayMicroseconds(5);
  digitalWrite(triggerPin, LOW);
  
  const float echoDurationUs = pulseIn(echoPin, HIGH);
  const float oneWaySeconds = echoDurationUs / 1000000.0 / 2.0;
  return oneWaySeconds * soundSpeedMetersPerSecond * 100.0;
}
