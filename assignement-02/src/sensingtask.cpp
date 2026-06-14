#include "sensingtask.h"

SensingTask::SensingTask(unsigned long period,
                         PirSensor* p, Sonar* s,
                         TempSensor* t, Context* c)
    : Task(period), pir(p), sonar(s), temp(t), ctx(c) {}

void SensingTask::tick() {
    ctx->setDist(sonar->readCM());
    ctx->setTemp(temp->readCelsius());
    ctx->setMotion(pir->detect());
}
