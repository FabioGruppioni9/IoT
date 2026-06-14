#ifndef __LED_TASK__
#define __LED_TASK__

#include "../kernel/task.h"
#include "../devices/led.h"
#include "../constants.h"

/**
 * Periodic task responsible for controlling system health status LEDs.
 * Green LED indicates normal operation, Red LED indicates fault condition.
 */
class SystemStatusLedTask : public Task {
  private:
    Led* greenStatusLed;
    Led* redStatusLed;
    volatile SystemHealthState* healthStateRef;
  public:
    SystemStatusLedTask(Led* greenLed, Led* redLed, volatile SystemHealthState* state);
    void tick();
};

#endif
