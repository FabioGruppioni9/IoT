#ifndef BUTTON_H
#define BUTTON_H

#include <Arduino.h>

// INPUT_PULLUP: LOW = premuto
class Button {
    int  pin;
    bool prev;

public:
    Button(int p);
    void begin();
    bool wasPressed(); // true una sola volta per pressione
};

#endif
