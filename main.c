#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "model.h"
#include "robot.h"
#include "policy.h"
#include "controller.h"
#include "view_cli.h"

#ifdef WITH_GUI
#include "view_gui.h"
#endif

/* Strict integer parsing: rejects "abc", "12x" and out-of-range values
   instead of silently turning them into 0 the way atoi() does. */
static int parse_int(const char *s, int min, int max, int *out) {
    char *end;
    errno = 0;
    long v = strtol(s, &end, 10);

    if (errno != 0 || end == s || *end != '\0' || v < min || v > max) {
        return -1;
    }

    *out = (int)v;
    return 0;
}

static void usage(const char *prog) {
    fprintf(stderr,
            "Usage: %s [options]\n"
            "Options:\n"
            "  --map FILE        Load map file\n"
            "  --policy NAME     Decision policy: greedy, cautious, explorer, random\n"
            "  --steps N         Maximum simulation steps (default: 200)\n"
            "  --delay MS        Delay between steps in ms (default: 0)\n"
            "  --seed N          Random seed\n"
            "  --rows N          Rows for random map (default: 10)\n"
            "  --cols N          Columns for random map (default: 14)\n"
            "  --hazard P        Hazard percentage for random map (default: 12)\n"
            "  --ore P           Ore percentage for random map (default: 8)\n"
            "  --gui             Use GUI if compiled with GUI support\n"
            "  --help            Show this help\n",
            prog);

    policy_list();
}

int main(int argc, char **argv) {
    Map m;
    Robot r;

    SimConfig cfg;
    cfg.max_steps = 200;
    cfg.delay_ms = 0;
    cfg.verbose = 1;

    char map_file[512] = "";
    char policy_name[64] = "explorer";

    int use_gui = 0;
    int rows = 10;
    int cols = 14;
    int hazard_percent = 12;
    int ore_percent = 8;
    unsigned int seed = (unsigned int)time(NULL);

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--map") == 0 && i + 1 < argc) {
            snprintf(map_file, sizeof(map_file), "%s", argv[++i]);
        } else if (strcmp(argv[i], "--policy") == 0 && i + 1 < argc) {
            snprintf(policy_name, sizeof(policy_name), "%s", argv[++i]);
        } else if (strcmp(argv[i], "--steps") == 0 && i + 1 < argc) {
            if (parse_int(argv[++i], 1, INT_MAX, &cfg.max_steps) != 0) {
                fprintf(stderr, "Invalid value for --steps: %s\n", argv[i]);
                return 1;
            }
        } else if (strcmp(argv[i], "--delay") == 0 && i + 1 < argc) {
            if (parse_int(argv[++i], 0, 60000, &cfg.delay_ms) != 0) {
                fprintf(stderr, "Invalid value for --delay: %s\n", argv[i]);
                return 1;
            }
        } else if (strcmp(argv[i], "--seed") == 0 && i + 1 < argc) {
            int s;
            if (parse_int(argv[++i], 0, INT_MAX, &s) != 0) {
                fprintf(stderr, "Invalid value for --seed: %s\n", argv[i]);
                return 1;
            }
            seed = (unsigned int)s;
        } else if (strcmp(argv[i], "--rows") == 0 && i + 1 < argc) {
            if (parse_int(argv[++i], 1, MAP_MAX, &rows) != 0) {
                fprintf(stderr, "Invalid value for --rows: %s\n", argv[i]);
                return 1;
            }
        } else if (strcmp(argv[i], "--cols") == 0 && i + 1 < argc) {
            if (parse_int(argv[++i], 1, MAP_MAX, &cols) != 0) {
                fprintf(stderr, "Invalid value for --cols: %s\n", argv[i]);
                return 1;
            }
        } else if (strcmp(argv[i], "--hazard") == 0 && i + 1 < argc) {
            if (parse_int(argv[++i], 0, 100, &hazard_percent) != 0) {
                fprintf(stderr, "Invalid value for --hazard: %s\n", argv[i]);
                return 1;
            }
        } else if (strcmp(argv[i], "--ore") == 0 && i + 1 < argc) {
            if (parse_int(argv[++i], 0, 100, &ore_percent) != 0) {
                fprintf(stderr, "Invalid value for --ore: %s\n", argv[i]);
                return 1;
            }
        } else if (strcmp(argv[i], "--gui") == 0) {
            use_gui = 1;
        } else if (strcmp(argv[i], "--help") == 0) {
            usage(argv[0]);
            return 0;
        } else {
            fprintf(stderr, "Unknown option: %s\n", argv[i]);
            usage(argv[0]);
            return 1;
        }
    }

    if (hazard_percent + ore_percent > 100) {
        fprintf(stderr, "--hazard + --ore must not exceed 100\n");
        return 1;
    }

    srand(seed);

    memset(&m, 0, sizeof(m));

    if (map_file[0] != '\0') {
        if (map_load(&m, map_file) != 0) {
            fprintf(stderr, "Failed to load map: %s\n", map_file);
            return 1;
        }
    } else {
        if (map_generate_random(&m, rows, cols,
                                hazard_percent, ore_percent,
                                seed) != 0) {
            fprintf(stderr, "Failed to generate random map\n");
            return 1;
        }
    }

    map_init_sensor(&m);

    robot_init(&r, m.base_row, m.base_col, 200);
    map_mark_explored(&m, r.row, r.col);

    const Policy *p = policy_find(policy_name);

    if (!p) {
        fprintf(stderr, "Unknown policy: %s\n", policy_name);
        policy_list();
        return 1;
    }

    printf("Map size: %dx%d\n", m.rows, m.cols);
    printf("Policy: %s\n", p->name);
    printf("Initial ore: %d\n", map_count_ore(&m));

    if (use_gui) {
#ifdef WITH_GUI
        return view_gui_run(&m, &r, p, cfg.max_steps, cfg.delay_ms);
#else
        fprintf(stderr, "GUI support is not enabled. Build with: make gui\n");
        return 1;
#endif
    }

    return controller_run_cli(&m, &r, p, &cfg);
}
