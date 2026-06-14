#ifndef __BUTTON__
#define __BUTTON__

#include <Arduino.h>

class Button {
  private:
    int inputPin;
  public:
    Button(int pin);
    bool isPressed();
};

#endif
