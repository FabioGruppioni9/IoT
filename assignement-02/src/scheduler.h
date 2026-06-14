#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "task.h"

class Scheduler {
    static const int MAX = 8;
    Task* list[MAX];
    int   n;

public:
    Scheduler() : n(0) {}
    void add(Task* t);
    void run();
};

#endif
