#include "display.h"

Display::Display(uint8_t addr, uint8_t cols, uint8_t rows) {
    lcd   = new LiquidCrystal_I2C(addr, cols, rows);
    shown = "";
}

void Display::begin() {
    delay(100);       // attende stabilizzazione alimentazione LCD
    lcd->init();
    lcd->backlight();
}

void Display::show(const String& msg) {
    if (msg == shown) return;
    shown = msg;
    lcd->clear();
    lcd->setCursor(0, 0);
    lcd->print(msg);
}