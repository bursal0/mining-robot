#ifndef ROBOT_H
#define ROBOT_H

#include "model.h"

typedef enum {
    MOVE_NONE,
    MOVE_UP,
    MOVE_DOWN,
    MOVE_LEFT,
    MOVE_RIGHT
} Move;

typedef struct {
    int row;
    int col;

    int steps;
    int ore_collected;
    int energy;

    int active;
} Robot;

void robot_init(Robot *r, int row, int col, int energy);
int robot_apply_move(Robot *r, const Map *m, Move mv);
const char *move_name(Move mv);

#endif