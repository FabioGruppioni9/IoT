#include "sonar.h"

Sonar::Sonar(int t, int e) : trig(t), echo(e) {}

void Sonar::begin() {
    pinMode(trig, OUTPUT);
    pinMode(echo, INPUT);
    digitalWrite(trig, LOW);
}

float Sonar::readCM() {
    digitalWrite(trig, LOW);  delayMicroseconds(2);
    digitalWrite(trig, HIGH); delayMicroseconds(10);
    digitalWrite(trig, LOW);
    long us = pulseIn(echo, HIGH, 25000UL);
    return (us == 0) ? 999.0 : us / 58.0;
}
