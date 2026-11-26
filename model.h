#ifndef MODEL_H
#define MODEL_H

#define MAP_MAX 32

typedef struct {
    int rows;
    int cols;

    int hazard[MAP_MAX][MAP_MAX];       /* 1 if hazard */
    int ore[MAP_MAX][MAP_MAX];          /* 1 if ore present */
    int explored[MAP_MAX][MAP_MAX];     /* 1 if robot has visited/exposed */
    int hazard_count[MAP_MAX][MAP_MAX]; /* nearby hazard count */

    int base_row;
    int base_col;
} Map;

int map_load(Map *m, const char *filename);
int map_generate_random(Map *m, int rows, int cols,
                        int hazard_percent, int ore_percent,
                        unsigned int seed);

void map_init_sensor(Map *m);

int map_in_bounds(const Map *m, int r, int c);
int map_is_safe(const Map *m, int r, int c);
int map_has_ore(const Map *m, int r, int c);
int map_count_ore(const Map *m);

void map_mark_explored(Map *m, int r, int c);
void map_reveal_safe_area(Map *m, int r, int c); /* optional bonus */

#endif