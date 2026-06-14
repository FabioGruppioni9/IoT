#ifndef LED_H
#define LED_H

#include <Arduino.h>

class Led {
    int pin;
public:
    Led(int p);
    void begin();
    void on();
    void off();
    void blink(); // periodo 500ms
};

#endif
