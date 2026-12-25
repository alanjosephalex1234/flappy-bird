/*
 * ground.c
 *
 * The ground never really moves. Only its stripes shift left, and they
 * jump back after one full repeat. Since every stripe looks the same,
 * the jump is invisible and the ground seems to scroll forever.
 */
#include "ground.h"
#include "constants.h"

#define STRIPE_W 20       /* width of one dark stripe */
#define STRIPE_SPACING 40 /* from the start of one stripe to the next */

void drawGround(SDL_Renderer *renderer, int offset){
    /* Light sand base across the whole width */
    SDL_Rect ground = {0, WINDOW_H - GROUND_H, WINDOW_W, GROUND_H};
    SDL_SetRenderDrawColor(renderer, 222, 190, 120, 255);
    SDL_RenderFillRect(renderer, &ground);

    /* Darker stripes on top. offset is zero or negative, so the first
     * stripe can start partly off the left edge. */
    SDL_SetRenderDrawColor(renderer, 196, 160, 90, 255);
    for(int x = offset; x < WINDOW_W; x += STRIPE_SPACING){
        SDL_Rect stripe = {x, WINDOW_H - GROUND_H, STRIPE_W, GROUND_H};
        SDL_RenderFillRect(renderer, &stripe);
    }
}

void updateGround(int *offset){
    /* Same speed as the pipes, so they look fixed to the ground.
     * PIPE_V is negative, so this moves left. */
    *offset += PIPE_V;

    /* Shifted by one full repeat: start again */
    if(*offset <= -STRIPE_SPACING){
        *offset = 0;
    }
}