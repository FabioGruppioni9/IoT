#include "logictask.h"

LogicTask::LogicTask(unsigned long period,
                     Context* c, Display* d, HangarDoor* dr,
                     Led* l1, Led* l2, Led* l3, Button* b)
    : Task(period), ctx(c), display(d), door(dr),
      l1(l1), l2(l2), l3(l3), btn(b),
      currentState(INSIDE), prevState(INSIDE) {}

void LogicTask::begin() {
    l1->begin(); l2->begin(); l3->begin();
    btn->begin();
    door->begin();
    display->begin();
    l1->on();
    display->show("DRONE INSIDE");
    ctx->setState(INSIDE);
}

// ================================================================
//  FSM TEMPERATURA
//  Controlla TEMP1 (? PREALARM) e TEMP2 (? ALARM).
//  Ritorna true solo se l'allarme e' appena scattato.
// ================================================================
bool LogicTask::temperatureFSM() {
    float t = ctx->getTemp();

    // Monitoraggio attivo solo quando drone e' dentro.
    // Reset dei timer per evitare falsi trigger al rientro del drone.
    if (currentState == DRONEOUT) {
        preTimer.stop();
        alarmTimer.stop();
        return false;
    }

    // ---- TEMP2 ? ALARM ----
    if (t >= TEMP2) {
        if (!alarmTimer.isRunning()) alarmTimer.start();
        if (alarmTimer.elapsed(T4)) {
            door->close();
            l1->off(); l2->off(); l3->on();
            display->show("ALARM");
            // Se il sonar misura > D1 il drone e' fisicamente fuori dall'hangar
            if (ctx->getDist() > D1) Serial.println("ALARM:DRONE_OUTSIDE");
            currentState = ALARM;
            preTimer.stop(); alarmTimer.stop();
            return true;
        }
    } else {
        alarmTimer.stop();
    }

    // ---- TEMP1 ? PREALARM (solo da stati normali) ----
    if (currentState != PREALARM) {
        if (t >= TEMP1) {
            if (!preTimer.isRunning()) preTimer.start();
            if (preTimer.elapsed(T3)) {
                prevState    = currentState;
                currentState = PREALARM;
                preTimer.stop();
            }
        } else {
            preTimer.stop();
        }
    } else {
        // In PREALARM: temperatura rientrata ? torna allo stato precedente
        if (t < TEMP1) {
            currentState = prevState;
            Serial.println("PREALARM:OFF");
        }
    }

    return false;
}

// ================================================================
//  FSM PRINCIPALE
// ================================================================
void LogicTask::tick() {

    if (temperatureFSM()) {
        ctx->setState(currentState);
        return;
    }

    float dist   = ctx->getDist();
    bool  motion = ctx->getMotion();

    switch (currentState) {

        case INSIDE:
            display->show("DRONE INSIDE");
            if (ctx->needsTakeoff() && currentState != PREALARM) {
                ctx->setTakeoff(false);
                l1->off();
                door->open();
                display->show("TAKE OFF");
                stateTimer.stop();
                currentState = TAKEOFF;
            }
            break;

        case TAKEOFF:
            l2->blink();
            if (dist >= D1 && !stateTimer.isRunning()) {
                stateTimer.start();
            } else if (dist < D1) {
                stateTimer.stop();
            } else if (stateTimer.elapsed(T1)) {
                door->close();
                display->show("DRONE OUT");
                l2->off();
                stateTimer.stop();
                currentState = DRONEOUT;
            }
            break;

        case DRONEOUT:
            display->show("DRONE OUT");
            if (ctx->needsLand() && motion) {
                ctx->setLand(false);
                door->open();
                display->show("LANDING");
                stateTimer.stop();
                currentState = LANDING;
            }
            break;

        case LANDING:
            l2->blink();
            if (dist <= D2 && !stateTimer.isRunning()) {
                stateTimer.start();
            } else if (dist > D2) {
                stateTimer.stop();
            } else if (stateTimer.elapsed(T2)) {
                door->close();
                display->show("DRONE INSIDE");
                l1->on(); l2->off();
                stateTimer.stop();
                currentState = INSIDE;
            }
            break;

        case PREALARM:
            // Completa decollo in corso
            if (prevState == TAKEOFF) {
                l2->blink();
                if (dist >= D1 && !stateTimer.isRunning()) stateTimer.start();
                else if (dist < D1)                        stateTimer.stop();
                else if (stateTimer.elapsed(T1)) {
                    door->close();
                    display->show("DRONE OUT");
                    l2->off(); stateTimer.stop();
                    prevState = DRONEOUT;
                }
            }
            // Completa atterraggio in corso
            if (prevState == LANDING) {
                l2->blink();
                if (dist <= D2 && !stateTimer.isRunning()) stateTimer.start();
                else if (dist > D2)                        stateTimer.stop();
                else if (stateTimer.elapsed(T2)) {
                    door->close();
                    display->show("DRONE INSIDE");
                    l1->on(); l2->off(); stateTimer.stop();
                    prevState = INSIDE;
                }
            }
            // Blocca nuovi comandi in pre-allarme
            ctx->setTakeoff(false);
            ctx->setLand(false);
            break;

        case ALARM:
            if (btn->wasPressed() || ctx->needsReset()) {
                ctx->setReset(false);
                l3->off();
                if (prevState == DRONEOUT) {
                    display->show("DRONE OUT");
                    currentState = DRONEOUT;
                } else {
                    l1->on();
                    display->show("DRONE INSIDE");
                    currentState = INSIDE;
                }
            }
            break;
    }

    ctx->setState(currentState);
}
