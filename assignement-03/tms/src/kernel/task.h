#ifndef __TASK__
#define __TASK__

class Task {

public:
  Task(){
    active = false;
    periodic = false;
    completed = false;
    periodMs = 0;
    elapsedMs = 0;
  }

  virtual void init(int period){
    periodMs = period;
    periodic = true;  
    active = true;
    completed = false;
    elapsedMs = 0;
  }

  virtual void init(){
    elapsedMs = 0;
    periodic = false;
    active = true;
    completed = false;
  }

  virtual void tick() = 0;

  bool updateAndCheckTime(int basePeriod){
    elapsedMs += basePeriod;
    if (elapsedMs < periodMs){
      return false;
    }

    elapsedMs = 0;
    return true;
  }

  void setCompleted(){
    completed = true;
    active = false;
  }

  bool isCompleted(){
    return completed;
  }

  bool isPeriodic(){
    return periodic;
  }

  bool isActive(){
    return active;
  }

  virtual void setActive(bool active){
    elapsedMs = 0;
    this->active = active;
  }
  
private:

  int periodMs;
  int elapsedMs;
  bool active;
  bool periodic;
  bool completed;

};

#endif
