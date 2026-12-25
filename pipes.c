#include <stdlib.h>    // rand

#include "constants.h"
#include "pipes.h"

void setupPipes(SDL_Rect topPipe[], SDL_Rect bottomPipe[]){
    for(int i = 0; i < PIPE_COUNT; i++){
        // Height of the top pipe, which is also where the gap begins.
        // It is a random number from MIN_GAP to MAX_GAP.
        int gapY = (rand() % (MAX_GAP - MIN_GAP + 1)) + MIN_GAP;

        // Each pair starts SPACING pixels after the one before it.
        int x = PIPE_X + (i * SPACING);

        topPipe[i].x = x;
        topPipe[i].y = 0;
        topPipe[i].w = PIPE_W;
        topPipe[i].h = gapY;

        bottomPipe[i].x = x;
        bottomPipe[i].y = gapY + GAP_H;
        bottomPipe[i].w = PIPE_W;
        bottomPipe[i].h = WINDOW_H - (gapY + GAP_H);    // reaches the bottom
    }
}

void drawPipe(SDL_Renderer *renderer, SDL_Rect pipe, bool isTop){

    // The cap is the wider lip at the end that faces the gap.
    // It must be worked out before the body is made narrower.
    SDL_Rect cap = {pipe.x, 0, pipe.w, 30};
    if(isTop){
        cap.y = pipe.h - 30;    // bottom end of a top pipe
    }
    else{
        cap.y = pipe.y;         // top end of a bottom pipe
    }

    // The body is 5 pixels narrower than the cap on each side.
    // "pipe" is a copy, so the real pipe in main is not changed.
    pipe.x += 5;
    pipe.w -= 10;

    /* ----- Body: base colour, highlight, shadow, outline ----- */

    SDL_SetRenderDrawColor(renderer, 44, 176, 26, 255);
    SDL_RenderFillRect(renderer, &pipe);

    // Light on the left and shade on the right make it look round.
    SDL_Rect bodyHighlight = {pipe.x + 10, pipe.y, 12, pipe.h};
    SDL_SetRenderDrawColor(renderer, 120, 220, 80, 255);
    SDL_RenderFillRect(renderer, &bodyHighlight);

    SDL_Rect bodyShadow = {pipe.x + pipe.w - 16, pipe.y, 16, pipe.h};
    SDL_SetRenderDrawColor(renderer, 30, 125, 18, 255);
    SDL_RenderFillRect(renderer, &bodyShadow);

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderDrawRect(renderer, &pipe);

    /* ----- Cap: the same layers in darker greens ----- */

    SDL_SetRenderDrawColor(renderer, 0, 100, 0, 255);
    SDL_RenderFillRect(renderer, &cap);

    // 15 and 21 include the 5 pixel overhang, so these line up
    // with the highlight and shadow on the body.
    SDL_Rect capHighlight = {cap.x + 15, cap.y, 12, cap.h};
    SDL_SetRenderDrawColor(renderer, 50, 160, 40, 255);
    SDL_RenderFillRect(renderer, &capHighlight);

    SDL_Rect capShadow = {cap.x + cap.w - 21, cap.y, 21, cap.h};
    SDL_SetRenderDrawColor(renderer, 0, 70, 0, 255);
    SDL_RenderFillRect(renderer, &capShadow);

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderDrawRect(renderer, &cap);
}