#include "context.h"

Context::Context()
    : dist(999), temp(20), motion(false),
      cmdTakeoff(false), cmdLand(false), cmdReset(false),
      state(INSIDE) {}

void  Context::setDist(float d)   { dist   = d; }
void  Context::setTemp(float t)   { temp   = t; }
void  Context::setMotion(bool m)  { motion = m; }
void  Context::setTakeoff(bool v) { cmdTakeoff = v; }
void  Context::setLand(bool v)    { cmdLand    = v; }
void  Context::setReset(bool v)   { cmdReset   = v; }
void  Context::setState(State s)  { state = s; }

float Context::getDist()      const { return dist;       }
float Context::getTemp()      const { return temp;       }
bool  Context::getMotion()    const { return motion;     }
bool  Context::needsTakeoff() const { return cmdTakeoff; }
bool  Context::needsLand()    const { return cmdLand;    }
bool  Context::needsReset()   const { return cmdReset;   }
State Context::getState()     const { return state;      }
