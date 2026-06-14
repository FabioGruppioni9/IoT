#ifndef TIMER_H
#define TIMER_H

#include <Arduino.h>

class Timer {
    unsigned long startMs;
    bool          running;

public:
    Timer() : startMs(0), running(false) {}

    void start()  { startMs = millis(); running = true;  }
    void stop()   { running = false; }
    bool isRunning() const { return running; }

    bool elapsed(unsigned long ms) const {
        return running && (millis() - startMs >= ms);
    }
};

#endif
