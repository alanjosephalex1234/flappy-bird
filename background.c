#include "background.h"
#include "constants.h"

void drawBackground(SDL_Renderer *renderer){
    int r, g, b, rb, rt, gb, gt, bb, bt;
    rb = 200; rt = 80; gb = 230; gt = 160; bb = 245; bt = 230;
    for(int i = 0; i < WINDOW_H; i++){
        r = rt + (rb - rt) * i / WINDOW_H;
        g = gt + (gb - gt) * i / WINDOW_H;
        b = bt + (bb - bt) * i / WINDOW_H;
        SDL_SetRenderDrawColor(renderer, r, g, b, SDL_ALPHA_OPAQUE);
        SDL_RenderDrawLine(renderer, 0, i, WINDOW_W, i);
    }
}