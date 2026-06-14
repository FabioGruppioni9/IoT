#ifndef CONTEXT_H
#define CONTEXT_H

#include "constants.h"

class Context {
    float dist, temp;
    bool  motion;
    bool  cmdTakeoff, cmdLand, cmdReset;
    State state;

public:
    Context();

    // Setter sensori separati
    void setDist(float d);
    void setTemp(float t);
    void setMotion(bool m);

    // Setter comandi
    void setTakeoff(bool v);
    void setLand(bool v);
    void setReset(bool v);
    void setState(State s);

    // Getter
    float getDist()   const;
    float getTemp()   const;
    bool  getMotion() const;
    bool  needsTakeoff() const;
    bool  needsLand()    const;
    bool  needsReset()   const;
    State getState()     const;
};

#endif
