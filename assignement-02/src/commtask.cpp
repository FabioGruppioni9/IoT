#include "commtask.h"
#include "constants.h"

CommTask::CommTask(unsigned long period, Context* c)
    : Task(period), ctx(c), buf(""), lastState(ALARM) {}

void CommTask::receive() {
    while (Serial.available()) {
        char c = (char)Serial.read();
        if (c == '\n' || c == '\r') {
            buf.trim();
            if      (buf == "CMD:TAKEOFF") ctx->setTakeoff(true);
            else if (buf == "CMD:LAND")    ctx->setLand(true);
            else if (buf == "CMD:RESET")   ctx->setReset(true);
            buf = "";
        } else {
            buf += c;
        }
    }
}

void CommTask::transmit() {
    // Invia stato solo quando cambia
    State s = ctx->getState();
    if (s != lastState) {
        lastState = s;
        switch (s) {
            case INSIDE:   Serial.println("STATE:DRONE_INSIDE"); break;
            case TAKEOFF:  Serial.println("STATE:TAKE_OFF");     break;
            case DRONEOUT: Serial.println("STATE:DRONE_OUT");    break;
            case LANDING:  Serial.println("STATE:LANDING");      break;
            case PREALARM: Serial.println("PREALARM:ON");        break;
            case ALARM:    Serial.println("STATE:ALARM");        break;
        }
    }
    // Telemetria sempre
    Serial.print("TEMP:"); Serial.println(ctx->getTemp(), 1);
    Serial.print("DIST:"); Serial.println((int)ctx->getDist());
    Serial.print("MOV:");  Serial.println(ctx->getMotion() ? "SI" : "NO");
}

void CommTask::tick() {
    receive();
    transmit();
}
