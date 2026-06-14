#ifndef SENSINGTASK_H
#define SENSINGTASK_H

#include "task.h"
#include "context.h"
#include "pirsensor.h"
#include "sonar.h"
#include "tempsensor.h"

class SensingTask : public Task {
    PirSensor*  pir;
    Sonar*      sonar;
    TempSensor* temp;
    Context*    ctx;

public:
    SensingTask(unsigned long period,
                PirSensor* pir, Sonar* sonar,
                TempSensor* temp, Context* ctx);
    void tick();
};

#endif
