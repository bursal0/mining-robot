#ifndef CONTROLLER_H
#define CONTROLLER_H

#include "model.h"
#include "robot.h"
#include "policy.h"

typedef struct {
    int max_steps;
    int delay_ms;
    int verbose;
} SimConfig;

void controller_step(Map *m, Robot *r, const Policy *p);
int controller_run_cli(Map *m, Robot *r, const Policy *p,
                       const SimConfig *cfg);

#endif
