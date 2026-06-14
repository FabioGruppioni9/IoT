#include "pirsensor.h"

PirSensor::PirSensor(int p) : pin(p) {}

void PirSensor::begin() { pinMode(pin, INPUT); }

bool PirSensor::detect() { return digitalRead(pin) == HIGH; }
