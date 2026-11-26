#ifndef POLICY_H
#define POLICY_H

#include "model.h"
#include "robot.h"

/* A policy is a function that takes the map and robot state,
   and returns the next move. */
typedef Move (*policy_fn)(const Map *m, const Robot *r);

typedef struct {
    const char *name;
    policy_fn choose;
} Policy;

Move policy_greedy_ore(const Map *m, const Robot *r);
Move policy_cautious(const Map *m, const Robot *r);
Move policy_explorer(const Map *m, const Robot *r);
Move policy_random(const Map *m, const Robot *r);

const Policy *policy_find(const char *name);
void policy_list(void);

#endif
