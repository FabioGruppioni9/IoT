#ifndef LOGICTASK_H
#define LOGICTASK_H

#include "task.h"
#include "context.h"
#include "display.h"
#include "hangardoor.h"
#include "led.h"
#include "button.h"
#include "timer.h"
#include "constants.h"

class LogicTask : public Task {
    Context*    ctx;
    Display*    display;
    HangarDoor* door;
    Led*        l1;
    Led*        l2;
    Led*        l3;
    Button*     btn;

    State currentState;
    State prevState;    // stato prima di PREALARM

    Timer stateTimer;   // T1/T2: conferma distanza
    Timer preTimer;     // T3:    pre-allarme
    Timer alarmTimer;   // T4:    allarme

    // Gestisce la temperatura — ritorna true se l'allarme e' appena scattato
    bool temperatureFSM();

public:
    LogicTask(unsigned long period,
              Context* ctx, Display* d, HangarDoor* door,
              Led* l1, Led* l2, Led* l3, Button* btn);
    void begin();
    void tick();
};

#endif
