#ifndef __SCHEDULER__
#define __SCHEDULER__

#include "task.h"

#define SCHEDULER_CAPACITY 50

class Scheduler {
  
  int tickPeriodMs;
  int taskCount;
  unsigned long previousTick;
  Task* tasks[SCHEDULER_CAPACITY];  

public:
  void init(int basePeriodMs);  
  virtual bool addTask(Task* task);  
  virtual void schedule();
};

#endif
