#ifndef __LED__
#define __LED__

#include <Arduino.h>

class Led {
  private:
    int outputPin;
  public:
    Led(int pin);
    void on();
    void off();
};

#endif
