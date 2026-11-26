#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "policy.h"

typedef struct {
    Move mv;
    int dr;
    int dc;
} MoveDelta;

static const MoveDelta deltas[] = {
    { MOVE_UP,    -1,  0 },
    { MOVE_DOWN,   1,  0 },
    { MOVE_LEFT,   0, -1 },
    { MOVE_RIGHT,  0,  1 },
};

#define NUM_DIRECTIONS 4

static int manhattan(int r1, int c1, int r2, int c2) {
    int dr = r1 - r2;
    int dc = c1 - c2;

    if (dr < 0) dr = -dr;
    if (dc < 0) dc = -dc;

    return dr + dc;
}

static int valid_neighbor(const Map *m, const Robot *r,
                          const MoveDelta *d,
                          int *nr, int *nc) {
    int tr = r->row + d->dr;
    int tc = r->col + d->dc;

    if (!map_in_bounds(m, tr, tc)) {
        return 0;
    }

    if (m->hazard[tr][tc]) {
        return 0;
    }

    if (nr) *nr = tr;
    if (nc) *nc = tc;

    return 1;
}

static int find_nearest_ore(const Map *m, int r, int c,
                            int *best_r, int *best_c) {
    /* TODO:
       Scan the whole map and find the ore cell with the
       smallest Manhattan distance to (r, c).

       Set *best_r and *best_c to that cell.
       Return 1 if ore exists, 0 otherwise.
    */

    int best_dist = INT_MAX;
    int found = 0;

    for (int i = 0; i < m->rows; i++) {
        for (int j = 0; j < m->cols; j++) {
            if (m->ore[i][j]) {
                int dist = manhattan(r, c, i, j);
                if (dist < best_dist) {
                    best_dist = dist;
                    *best_r = i;
                    *best_c = j;
                    found = 1;
                }
            }
        }
    }

    return found;
}

/* Breadth-first search over safe cells. Returns the first move on a
   shortest path to the nearest *reachable* ore, or MOVE_NONE if no ore
   can be reached. Unlike plain Manhattan greed, this never oscillates
   around obstacles and never chases ore that is walled off by hazards. */
static Move bfs_first_move_to_ore(const Map *m, const Robot *r) {
    int visited[MAP_MAX][MAP_MAX] = {{0}};
    Move first[MAP_MAX][MAP_MAX];
    int queue_r[MAP_MAX * MAP_MAX];
    int queue_c[MAP_MAX * MAP_MAX];
    int head = 0, tail = 0;

    visited[r->row][r->col] = 1;
    queue_r[tail] = r->row;
    queue_c[tail] = r->col;
    tail++;

    while (head < tail) {
        int cr = queue_r[head];
        int cc = queue_c[head];
        head++;

        for (int i = 0; i < NUM_DIRECTIONS; i++) {
            int nr = cr + deltas[i].dr;
            int nc = cc + deltas[i].dc;

            if (!map_is_safe(m, nr, nc) || visited[nr][nc]) {
                continue;
            }

            visited[nr][nc] = 1;
            first[nr][nc] = (cr == r->row && cc == r->col)
                                ? deltas[i].mv
                                : first[cr][cc];

            if (m->ore[nr][nc]) {
                return first[nr][nc];
            }

            queue_r[tail] = nr;
            queue_c[tail] = nc;
            tail++;
        }
    }

    return MOVE_NONE;
}

Move policy_greedy_ore(const Map *m, const Robot *r) {
    int target_row, target_col;

    if (!find_nearest_ore(m, r->row, r->col,
                          &target_row, &target_col)) {
        return MOVE_NONE;
    }

    return bfs_first_move_to_ore(m, r);
}

/* Cautious = risk-aware shortest path. Dijkstra over safe cells where
   entering a cell costs 1 + 4 * (number of neighbouring hazards), so the
   robot accepts a longer route if it keeps it away from danger. Returns
   the first move toward the cheapest-to-reach ore. */
Move policy_cautious(const Map *m, const Robot *r) {
    int dist[MAP_MAX][MAP_MAX];
    int done[MAP_MAX][MAP_MAX] = {{0}};
    Move first[MAP_MAX][MAP_MAX];

    for (int i = 0; i < m->rows; i++) {
        for (int j = 0; j < m->cols; j++) {
            dist[i][j] = INT_MAX;
            first[i][j] = MOVE_NONE;
        }
    }

    dist[r->row][r->col] = 0;

    for (;;) {
        int cr = -1, cc = -1, best = INT_MAX;

        for (int i = 0; i < m->rows; i++) {
            for (int j = 0; j < m->cols; j++) {
                if (!done[i][j] && dist[i][j] < best) {
                    best = dist[i][j];
                    cr = i;
                    cc = j;
                }
            }
        }

        if (cr < 0) {
            return MOVE_NONE;          /* no reachable ore */
        }

        done[cr][cc] = 1;

        if (m->ore[cr][cc] && !(cr == r->row && cc == r->col)) {
            return first[cr][cc];
        }

        for (int i = 0; i < NUM_DIRECTIONS; i++) {
            int nr = cr + deltas[i].dr;
            int nc = cc + deltas[i].dc;

            if (!map_is_safe(m, nr, nc) || done[nr][nc]) {
                continue;
            }

            int cost = best + 1 + 4 * m->hazard_count[nr][nc];

            if (cost < dist[nr][nc]) {
                dist[nr][nc] = cost;
                first[nr][nc] = (cr == r->row && cc == r->col)
                                    ? deltas[i].mv
                                    : first[cr][cc];
            }
        }
    }
}

Move policy_explorer(const Map *m, const Robot *r) {
    /* TODO:
       Prefer unexplored safe cells.

       Suggested scoring:
       score = 0   if NOT explored
       score = 100 if already explored
       score += hazard_count[nr][nc]  // tie-breaker

       Choose the neighbor with the lowest score.
    */

    int best_score = INT_MAX;
    Move best_move = MOVE_NONE;

    for (int i = 0; i < NUM_DIRECTIONS; i++) {
        int nr, nc;

        if (!valid_neighbor(m, r, &deltas[i], &nr, &nc)) {
            continue;
        }

        int score = 0;

        if (m->explored[nr][nc]) {
            score = 100;
        }

        score += m->hazard_count[nr][nc];

        if (score < best_score) {
            best_score = score;
            best_move = deltas[i].mv;
        }
    }

    return best_move;
}

Move policy_random(const Map *m, const Robot *r) {
    Move options[NUM_DIRECTIONS];
    int n = 0;

    for (int i = 0; i < NUM_DIRECTIONS; i++) {
        int nr, nc;

        if (valid_neighbor(m, r, &deltas[i], &nr, &nc)) {
            options[n++] = deltas[i].mv;
        }
    }

    if (n == 0) {
        return MOVE_NONE;
    }

    return options[rand() % n];
}

static const Policy policies[] = {
    { "greedy",   policy_greedy_ore },
    { "cautious", policy_cautious },
    { "explorer", policy_explorer },
    { "random",   policy_random },
};

const Policy *policy_find(const char *name) {
    int count = sizeof(policies) / sizeof(policies[0]);

    for (int i = 0; i < count; i++) {
        if (strcmp(policies[i].name, name) == 0) {
            return &policies[i];
        }
    }

    return NULL;
}

void policy_list(void) {
    int count = sizeof(policies) / sizeof(policies[0]);

    fprintf(stderr, "Available policies:\n");

    for (int i = 0; i < count; i++) {
        fprintf(stderr, "  %s\n", policies[i].name);
    }
}
