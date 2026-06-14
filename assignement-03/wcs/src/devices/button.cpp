#include "button.h"

Button::Button(int pin) : inputPin(pin) {
    pinMode(inputPin, INPUT);
}

bool Button::isPressed() {
    return digitalRead(inputPin) == HIGH;
}
