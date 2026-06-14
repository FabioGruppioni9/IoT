#ifndef HANGARDOOR_H
#define HANGARDOOR_H

#include <Arduino.h>
#include <Servo.h>

class HangarDoor {
    Servo servo;
    int   pin;

public:
    HangarDoor(int p);
    void begin();
    void open();
    void close();
};

#endif
