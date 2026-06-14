#ifndef TASK_H
#define TASK_H

#include <Arduino.h>

class Task {
    unsigned long period;
    unsigned long lastRun;

public:
    Task(unsigned long p) : period(p), lastRun(0) {}

    bool shouldRun() {
        if (millis() - lastRun >= period) {
            lastRun = millis();
            return true;
        }
        return false;
    }

    virtual void tick() = 0;
};

#endif
