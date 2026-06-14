#include "tempsensor.h"

TempSensor::TempSensor(int p) : pin(p) {}

float TempSensor::readCelsius() {
    float v = analogRead(pin) * (5.0 / 1023.0);
    return (v - 0.5) * 100.0;
}
