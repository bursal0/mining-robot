
#include <stdio.h>

#include "robot.h"

void robot_init(Robot *r, int row, int col, int energy) {
    r->row = row;
    r->col = col;
    r->steps = 0;
    r->ore_collected = 0;
    r->energy = energy;
    r->active = 1;
}

const char *move_name(Move mv) {
    switch (mv) {
        case MOVE_UP:    return "UP";
        case MOVE_DOWN:  return "DOWN";
        case MOVE_LEFT:  return "LEFT";
        case MOVE_RIGHT: return "RIGHT";
        default:         return "NONE";
    }
}

int robot_apply_move(Robot *r, const Map *m, Move mv) {
    int nr = r->row;
    int nc = r->col;

    switch (mv) {
        case MOVE_UP:
            nr--;
            break;
        case MOVE_DOWN:
            nr++;
            break;
        case MOVE_LEFT:
            nc--;
            break;
        case MOVE_RIGHT:
            nc++;
            break;
        case MOVE_NONE:
        default:
            r->active = 0;
            return -1;
    }

    if (!map_in_bounds(m, nr, nc)) {
        r->active = 0;
        return -1;
    }

    if (m->hazard[nr][nc]) {
        r->active = 0;
        return -1;
    }

    r->row = nr;
    r->col = nc;
    r->steps++;

    return 0;
}