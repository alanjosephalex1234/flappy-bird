#include "ground.h"
#include "constants.h"

void drawGround(SDL_Renderer *renderer, int offset){
    SDL_Rect ground = {0, WINDOW_H - GROUND_H, WINDOW_W, GROUND_H};
    SDL_SetRenderDrawColor(renderer, 222, 190, 120, 255);
    SDL_RenderFillRect(renderer, &ground);
    SDL_SetRenderDrawColor(renderer, 196, 160, 90, 255);
    for(int x = offset; x < WINDOW_W; x += 40){
        SDL_Rect stripe = {x, WINDOW_H - GROUND_H, 20, GROUND_H};
        SDL_RenderFillRect(renderer, &stripe);
    }
}

void updateGround(int *offset){
    *offset += PIPE_V;
    if(*offset <= -40){
        *offset = 0;
    }
}