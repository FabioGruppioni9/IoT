#include "ledTask.h"

SystemStatusLedTask::SystemStatusLedTask(Led* greenLed, Led* redLed, volatile SystemHealthState* state) 
    : greenStatusLed(greenLed), redStatusLed(redLed), healthStateRef(state) {}

void SystemStatusLedTask::tick() {
    switch (*healthStateRef) {
        case OPERATIONAL:
            greenStatusLed->on();
            redStatusLed->off();
            break;
        case FAULT:
            greenStatusLed->off();
            redStatusLed->on();
            break;
    }
}
