#include <stdio.h>

#include "view_cli.h"

void view_cli_print(const Map *m, const Robot *r) {
    printf("  ");

    for (int c = 0; c < m->cols; c++) {
        printf("%d", c % 10);
    }

    printf("\n");

    for (int row = 0; row < m->rows; row++) {
        printf("%d ", row % 10);

        for (int col = 0; col < m->cols; col++) {
            char ch = '?';

            if (row == r->row && col == r->col) {
                ch = 'R';
            } else if (m->hazard[row][col]) {
                ch = 'H';
            } else if (m->ore[row][col]) {
                ch = 'O';
            } else if (row == m->base_row && col == m->base_col) {
                ch = 'B';
            } else if (m->explored[row][col]) {
                ch = '.';
            } else {
                ch = '?';
            }

            printf("%c", ch);
        }

        printf("\n");
    }
}

void view_cli_print_summary(const Map *m, const Robot *r) {
    printf("Robot active: %s\n", r->active ? "yes" : "no");
    printf("Steps: %d\n", r->steps);
    printf("Ore collected: %d\n", r->ore_collected);
    printf("Remaining ore: %d\n", map_count_ore(m));
    printf("Energy: %d\n", r->energy);
}