#ifndef CONSTANTS_H
#define CONSTANTS_H

#include <Arduino.h>

// ===== PIN =====
#define LED_PIN1    2    // LED verde  L1
#define LED_PIN2    3    // LED verde  L2
#define LED_PIN3    4    // LED rosso  L3
#define SERVO_PIN   5    // Servo motore porta
#define BTN_PIN     6    // Pulsante RESET (a GND)
#define PIR_PIN     11   // D-SUN PIR
#define ECHO_PIN    12   // HC-SR04 Echo
#define TRIG_PIN    13   // HC-SR04 Trig
#define TEMP_PIN    A3   // TMP36 gamba centrale

// ===== LCD I2C =====
#define LCD_ADDR  0x27
#define LCD_COLS  16
#define LCD_ROWS   2

// ===== SOGLIE =====
const float TEMP1 = 35.0;
const float TEMP2 = 45.0;
const float D1    = 30.0;
const float D2    = 15.0;

const unsigned long T1 = 2000;
const unsigned long T2 = 2000;
const unsigned long T3 = 5000;
const unsigned long T4 = 3000;

// ===== STATI FSM =====
enum State { INSIDE, TAKEOFF, DRONEOUT, LANDING, PREALARM, ALARM };

#endif