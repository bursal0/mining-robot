#ifdef WITH_GUI

#include <SDL2/SDL.h>
#include <stdio.h>

#include "view_gui.h"
#include "controller.h"

#define CELL_SIZE 32

static void draw_map(SDL_Renderer *renderer, const Map *m, const Robot *r) {
    for (int row = 0; row < m->rows; row++) {
        for (int col = 0; col < m->cols; col++) {
            SDL_Rect rect = {
                col * CELL_SIZE, row * CELL_SIZE,
                CELL_SIZE, CELL_SIZE
            };

            if (row == r->row && col == r->col) {
                SDL_SetRenderDrawColor(renderer, 0, 200, 0, 255);
            } else if (m->hazard[row][col]) {
                SDL_SetRenderDrawColor(renderer, 200, 0, 0, 255);
            } else if (m->ore[row][col]) {
                SDL_SetRenderDrawColor(renderer, 200, 200, 0, 255);
            } else if (row == m->base_row && col == m->base_col) {
                SDL_SetRenderDrawColor(renderer, 0, 0, 200, 255);
            } else if (m->explored[row][col]) {
                SDL_SetRenderDrawColor(renderer, 180, 180, 180, 255);
            } else {
                SDL_SetRenderDrawColor(renderer, 100, 100, 100, 255);
            }

            SDL_RenderFillRect(renderer, &rect);
        }
    }
}

int view_gui_run(Map *m, Robot *r, const Policy *p,
                 int max_steps, int delay_ms) {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return 1;
    }

    int width = m->cols * CELL_SIZE;
    int height = m->rows * CELL_SIZE;

    SDL_Window *window =
        SDL_CreateWindow("Mining Robot",
                         SDL_WINDOWPOS_CENTERED,
                         SDL_WINDOWPOS_CENTERED,
                         width, height,
                         0);

    if (!window) {
        fprintf(stderr, "SDL_CreateWindow failed: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer *renderer =
        SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    if (!renderer) {
        fprintf(stderr, "SDL_CreateRenderer failed: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    int running = 1;
    int step = 0;

    draw_map(renderer, m, r);
    SDL_RenderPresent(renderer);

    while (running &&
           r->active &&
           step < max_steps &&
           map_count_ore(m) > 0) {

        SDL_Event event;

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = 0;
            }

            if (event.type == SDL_KEYDOWN &&
                event.key.keysym.sym == SDLK_ESCAPE) {
                running = 0;
            }
        }

        if (!running) {
            break;
        }

        controller_step(m, r, p);

        SDL_SetRenderDrawColor(renderer, 20, 20, 20, 255);
        SDL_RenderClear(renderer);

        draw_map(renderer, m, r);

        SDL_RenderPresent(renderer);

        if (delay_ms > 0) {
            SDL_Delay(delay_ms);
        }

        step++;
    }

    /* Keep the final state on screen until the user closes the window,
       instead of vanishing the moment the simulation ends. */
    if (running) {
        printf("Simulation finished: steps=%d ore=%d remaining=%d. "
               "Press Esc or close the window.\n",
               r->steps, r->ore_collected, map_count_ore(m));

        SDL_Event event;
        while (running && SDL_WaitEvent(&event)) {
            if (event.type == SDL_QUIT ||
                (event.type == SDL_KEYDOWN &&
                 event.key.keysym.sym == SDLK_ESCAPE)) {
                running = 0;
            }
        }
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}

#endif
