#include "led.h"

Led::Led(int pin) : outputPin(pin) {
    pinMode(outputPin, OUTPUT);
    off();
}

void Led::on() {
    digitalWrite(outputPin, HIGH);
}

void Led::off() {
    digitalWrite(outputPin, LOW);
}
