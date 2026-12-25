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

    SDL_Rect strip1 = {pipe.x + 10, pipe.y, 12, pipe.h};
    SDL_SetRenderDrawColor(renderer, 120, 220, 80, 255);
    SDL_RenderFillRect(renderer, &strip1);

    SDL_Rect shadow1 = {pipe.x + pipe.w - 16, pipe.y, 16, pipe.h};
    SDL_SetRenderDrawColor(renderer, 30, 125, 18, 255);
    SDL_RenderFillRect(renderer, &shadow1);

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderDrawRect(renderer, &pipe);

    SDL_SetRenderDrawColor(renderer, 0, 100, 0, 255);
    SDL_RenderFillRect(renderer, &cap);

    SDL_Rect strip2 = {cap.x + 15, cap.y, 12, cap.h};
    SDL_SetRenderDrawColor(renderer, 50, 160, 40, 255);
    SDL_RenderFillRect(renderer, &strip2);

    SDL_Rect shadow2 = {cap.x + cap.w - 21, cap.y, 21, cap.h};
    SDL_SetRenderDrawColor(renderer, 0, 70, 0, 255);
    SDL_RenderFillRect(renderer, &shadow2);

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderDrawRect(renderer, &cap);
}