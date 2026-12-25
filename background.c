/*
 * background.c
 *
 * Draws the sky as a vertical gradient: one horizontal line per row of
 * pixels, each a slightly different colour from the one above it.
 */
#include "background.h"
#include "constants.h"

void drawBackground(SDL_Renderer *renderer){
    /* Colour at the top of the window (deeper blue) */
    const int topR = 80, topG = 160, topB = 230;
    /* Colour at the bottom of the window (pale, towards the horizon) */
    const int bottomR = 200, bottomG = 230, bottomB = 245;

    for(int y = 0; y < WINDOW_H; y++){
        /* Blend from top to bottom. y / WINDOW_H is how far down we are.
         * We multiply before dividing because these are integers:
         * y / WINDOW_H on its own would always be 0. */
        int r = topR + (bottomR - topR) * y / WINDOW_H;
        int g = topG + (bottomG - topG) * y / WINDOW_H;
        int b = topB + (bottomB - topB) * y / WINDOW_H;

        SDL_SetRenderDrawColor(renderer, r, g, b, SDL_ALPHA_OPAQUE);
        SDL_RenderDrawLine(renderer, 0, y, WINDOW_W, y);
    }
}