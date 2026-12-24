#include "pipes.h"
#include "constants.h"

void setupPipes(SDL_Rect topPipe[], SDL_Rect bottomPipe[]){

    int gapY;
    int i;

    for(i = 0; i < PIPE_COUNT; i++){
        gapY = (rand() % (MAX_GAP - MIN_GAP + 1)) + MIN_GAP;

        topPipe[i].x = PIPE_X + (i * SPACING);
        topPipe[i].y = 0;
        topPipe[i].w = PIPE_W;
        topPipe[i].h = gapY;

        bottomPipe[i].x = PIPE_X + (i * SPACING);
        bottomPipe[i].y = gapY + GAP_H;
        bottomPipe[i].w = PIPE_W;
        bottomPipe[i].h = WINDOW_H - (topPipe[i].h + GAP_H);
    }
}

void drawPipe(SDL_Renderer *renderer, SDL_Rect pipe, bool isTop){

    SDL_Rect cap = {pipe.x, 0, pipe.w, 30};
    if(isTop){
        cap.y = pipe.h - 30;
    }
    else{
        cap.y = pipe.y;
    }

    pipe.x += 5;
    pipe.w -= 10;

    SDL_SetRenderDrawColor(renderer, 44, 176, 26, 255);
    SDL_RenderFillRect(renderer, &pipe);

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderDrawRect(renderer, &pipe);

    SDL_SetRenderDrawColor(renderer, 0, 100, 0, 255);
    SDL_RenderFillRect(renderer, &cap);

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderDrawRect(renderer, &cap);
}