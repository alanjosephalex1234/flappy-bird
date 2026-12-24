#include "background.h"

void drawBackground(SDL_Renderer *renderer){
    int r, g, b, rb, rt, gb, gt, bb, bt;
    rb = 200; rt = 80; gb = 230; gt = 160; bb = 245; bt = 230;
    for(int i = 0; i < 600; i++){
        r = rt + (rb - rt) * i / 600;
        g = gt + (gb - gt) * i / 600;
        b = bt + (bb - bt) * i / 600;
        SDL_SetRenderDrawColor(renderer, r, g, b, SDL_ALPHA_OPAQUE);
        SDL_RenderDrawLine(renderer, 0, i, 800, i);
    }
}