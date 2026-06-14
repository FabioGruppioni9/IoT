#include "button.h"

Button::Button(int p) : pin(p), prev(false) {}

void Button::begin() {
    pinMode(pin, INPUT_PULLUP);
}

bool Button::wasPressed() {
    bool now     = (digitalRead(pin) == LOW);
    bool pressed = (now && !prev);
    prev = now;
    return pressed;
}
