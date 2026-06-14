#ifndef COMMTASK_H
#define COMMTASK_H

#include "task.h"
#include "context.h"
#include <Arduino.h>

class CommTask : public Task {
    Context* ctx;
    String   buf;
    State    lastState;

    void receive();
    void transmit();

public:
    CommTask(unsigned long period, Context* ctx);
    void tick();
};

#endif
