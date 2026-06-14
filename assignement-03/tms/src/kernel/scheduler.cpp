#include "scheduler.h"
#include <Arduino.h>

void Scheduler::init(int basePeriodMs){
  tickPeriodMs = basePeriodMs;
  taskCount = 0;
  previousTick = millis();
}

bool Scheduler::addTask(Task* task){
  if (taskCount >= SCHEDULER_CAPACITY) {
    return false;
  }

  tasks[taskCount] = task;
  taskCount++;
  return true;
}
  
void Scheduler::schedule(){     
  const unsigned long now = millis();
  if (now - previousTick >= tickPeriodMs) {
      previousTick += tickPeriodMs;
      
      for (int i = 0; i < taskCount; i++){
        Task* currentTask = tasks[i];
        if (currentTask->isActive()){
          if (currentTask->isPeriodic()){
            if (currentTask->updateAndCheckTime(tickPeriodMs)){
              currentTask->tick();
            }
          } else {
            currentTask->tick();
            if (currentTask->isCompleted()){
              currentTask->setActive(false);
            }
          }
        }
      }
  }
}
