#ifndef __SONAR_TASK__
#define __SONAR_TASK__

#include "../kernel/task.h"
#include "../devices/sonar.h"
#include <Arduino.h>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>

/**
 * Periodic task responsible for reading water level distance from sonar sensor.
 * Publishes measurements to a queue for processing by communication task.
 */
class DistanceSensingTask : public Task {
  private:
    Sonar* distanceSensor;
    QueueHandle_t measurementOutputQueue;
  public:
    DistanceSensingTask(Sonar* sensor, QueueHandle_t outputQueue);
    void tick();
};

#endif
