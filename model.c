#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "model.h"

int map_in_bounds(const Map *m, int r, int c) {
    return r >= 0 && r < m->rows && c >= 0 && c < m->cols;
}

int map_is_safe(const Map *m, int r, int c) {
    return map_in_bounds(m, r, c) && !m->hazard[r][c];
}

int map_has_ore(const Map *m, int r, int c) {
    return map_in_bounds(m, r, c) && m->ore[r][c];
}

int map_count_ore(const Map *m) {
    int count = 0;

    for (int r = 0; r < m->rows; r++) {
        for (int c = 0; c < m->cols; c++) {
            if (m->ore[r][c]) {
                count++;
            }
        }
    }

    return count;
}

void map_mark_explored(Map *m, int r, int c) {
    if (map_in_bounds(m, r, c)) {
        m->explored[r][c] = 1;
    }
}

void map_reveal_safe_area(Map *m, int r, int c) {
    /* Minesweeper-style flood fill: reveal (r, c); if it has no
       neighbouring hazards, keep revealing its unexplored safe neighbours. */
    if (!map_is_safe(m, r, c) || m->explored[r][c]) {
        return;
    }

    m->explored[r][c] = 1;

    if (m->hazard_count[r][c] != 0) {
        return;
    }

    for (int dr = -1; dr <= 1; dr++) {
        for (int dc = -1; dc <= 1; dc++) {
            if (dr != 0 || dc != 0) {
                map_reveal_safe_area(m, r + dr, c + dc);
            }
        }
    }
}

int map_load(Map *m, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        return -1;
    }

    int rows, cols;

    if (fscanf(file, "%d %d", &rows, &cols) != 2) {
        fclose(file);
        return -1;
    }

    if (rows <= 0 || rows > MAP_MAX ||
        cols <= 0 || cols > MAP_MAX) {
        fclose(file);
        return -1;
    }

    memset(m, 0, sizeof(*m));
    m->rows = rows;
    m->cols = cols;

    int base_count = 0;

    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < cols; col++) {
            char ch;

            if (fscanf(file, " %c", &ch) != 1) {
                fclose(file);
                return -1;
            }

            if (ch == 'H') {
                m->hazard[row][col] = 1;
            } else if (ch == 'O') {
                m->ore[row][col] = 1;
            } else if (ch == 'B') {
                if (++base_count > 1) {
                    fprintf(stderr, "Map error: more than one base 'B'\n");
                    fclose(file);
                    return -1;
                }
                m->base_row = row;
                m->base_col = col;
            } else if (ch != '.') {
                fprintf(stderr, "Map error: invalid cell '%c' at (%d,%d)\n",
                        ch, row, col);
                fclose(file);
                return -1;
            }
        }
    }

    char extra;
    if (fscanf(file, " %c", &extra) == 1) {
        fprintf(stderr, "Map error: extra data after %dx%d grid\n",
                rows, cols);
        fclose(file);
        return -1;
    }

    fclose(file);

    /* Without an explicit 'B' the base defaults to (0,0); it must be safe. */
    if (m->hazard[m->base_row][m->base_col]) {
        fprintf(stderr, "Map error: base cell is a hazard\n");
        return -1;
    }

    return 0;
}

int map_generate_random(Map *m, int rows, int cols,
                        int hazard_percent, int ore_percent,
                        unsigned int seed) {

    if (rows <= 0 || rows > MAP_MAX ||
        cols <= 0 || cols > MAP_MAX) {
        return -1;
    }

    memset(m, 0, sizeof(*m));
    m->rows = rows;
    m->cols = cols;
    srand(seed);

    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < cols; col++) {
            int value = rand() % 100;

            if (value < hazard_percent) {
                m->hazard[row][col] = 1;
            } else if (value < hazard_percent + ore_percent) {
                m->ore[row][col] = 1;
            }
        }
    }

    m->hazard[0][0] = 0;
    m->ore[0][0] = 0;

    return 0;
}

void map_init_sensor(Map *m) {
    for (int row = 0; row < m->rows; row++) {
        for (int col = 0; col < m->cols; col++) {
            if (m->hazard[row][col]) {
                m->hazard_count[row][col] = -1;
                continue;
            }

            int count = 0;

            for (int dr = -1; dr <= 1; dr++) {
                for (int dc = -1; dc <= 1; dc++) {
                    if (dr == 0 && dc == 0) {
                        continue;
                    }

                    int nr = row + dr;
                    int nc = col + dc;

                    if (map_in_bounds(m, nr, nc) && m->hazard[nr][nc]) {
                        count++;
                    }
                }
            }

            m->hazard_count[row][col] = count;
        }
    }
}
