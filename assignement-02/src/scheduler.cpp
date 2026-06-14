#include "scheduler.h"

void Scheduler::add(Task* t) {
    if (n < MAX) list[n++] = t;
}

void Scheduler::run() {
    for (int i = 0; i < n; i++)
        if (list[i]->shouldRun()) list[i]->tick();
}
