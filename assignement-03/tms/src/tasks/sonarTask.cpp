#include "sonarTask.h"

DistanceSensingTask::DistanceSensingTask(Sonar* sensor, QueueHandle_t outputQueue) 
    : distanceSensor(sensor), measurementOutputQueue(outputQueue) {}

void DistanceSensingTask::tick() {
    float measuredDistance = distanceSensor->getDistanceCM();
    xQueueOverwrite(measurementOutputQueue, &measuredDistance);
}
