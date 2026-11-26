#define _POSIX_C_SOURCE 199309L

#include <stdio.h>
#include <time.h>

#include "controller.h"
#include "view_cli.h"

static void sleep_ms(int ms) {
    if (ms <= 0) {
        return;
    }

    struct timespec ts;
    ts.tv_sec = ms / 1000;
    ts.tv_nsec = (ms % 1000) * 1000000L;

    nanosleep(&ts, NULL);
}

void controller_step(Map *m, Robot *r, const Policy *p) {
    if (!r->active) {
        return;
    }

    Move mv = p->choose(m, r);

    if (mv == MOVE_NONE) {
        r->active = 0;
        return;
    }

    if (robot_apply_move(r, m, mv) != 0) {
        r->active = 0;
        return;
    }

    map_mark_explored(m, r->row, r->col);

    if (m->ore[r->row][r->col]) {
        m->ore[r->row][r->col] = 0;
        r->ore_collected++;
    }

    r->energy--;

    if (r->energy <= 0) {
        r->active = 0;
    }
}

int controller_run_cli(Map *m, Robot *r, const Policy *p,
                       const SimConfig *cfg) {
    int step = 0;

    while (r->active &&
           step < cfg->max_steps &&
           map_count_ore(m) > 0) {

        if (cfg->verbose) {
            printf("\nStep %d\n", step);
            view_cli_print(m, r);
        }

        controller_step(m, r, p);

        if (cfg->delay_ms > 0) {
            sleep_ms(cfg->delay_ms);
        }

        step++;
    }

    printf("\nFinal state:\n");
    view_cli_print(m, r);
    view_cli_print_summary(m, r);

    return 0;
}