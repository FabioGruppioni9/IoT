#include "led.h"

Led::Led(int p) : pin(p) {}

void Led::begin() { pinMode(pin, OUTPUT); off(); }
void Led::on()    { digitalWrite(pin, HIGH); }
void Led::off()   { digitalWrite(pin, LOW);  }

void Led::blink() {
    digitalWrite(pin, (millis() % 500 < 250) ? HIGH : LOW);
}
