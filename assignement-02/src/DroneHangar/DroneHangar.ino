#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

#include "constants.h"
#include "context.h"
#include "scheduler.h"
#include "sensingtask.h"
#include "commtask.h"
#include "logictask.h"

// ===== Stato condiviso =====
Context ctx;

// ===== Hardware =====
PirSensor  pir(PIR_PIN);
Sonar      sonar(TRIG_PIN, ECHO_PIN);
TempSensor tempSensor(TEMP_PIN);
Button     btn(BTN_PIN);
Led        l1(LED_PIN1), l2(LED_PIN2), l3(LED_PIN3);
Display    display(LCD_ADDR, LCD_COLS, LCD_ROWS);
HangarDoor door(SERVO_PIN);

// ===== Task =====
SensingTask sensing(100, &pir, &sonar, &tempSensor, &ctx);
CommTask    comm(200,    &ctx);
LogicTask   logic(100,  &ctx, &display, &door, &l1, &l2, &l3, &btn);

// ===== Scheduler =====
Scheduler sched;

void setup() {
    Serial.begin(9600);
    Wire.begin();
    pir.begin();
    sonar.begin();
    btn.begin();

    logic.begin(); // inizializza display, door, LED

    sched.add(&sensing);
    sched.add(&comm);
    sched.add(&logic);
}

void loop() {
    sched.run();
}
