#ifndef DISPLAY_H
#define DISPLAY_H

#include <Arduino.h>
#include <LiquidCrystal_I2C.h>

// Un solo metodo show(msg) — scrive solo se il messaggio cambia
class Display {
    LiquidCrystal_I2C* lcd;
    String             shown;

public:
    Display(uint8_t addr, uint8_t cols, uint8_t rows);
    void begin();
    void show(const String& msg);
};

#endif
