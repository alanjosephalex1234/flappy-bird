#ifndef PIPES_H
#define PIPES_H

#include <SDL2/SDL.h>

void drawPipe(SDL_Renderer *renderer, SDL_Rect pipe, bool isTop);
void setupPipes(SDL_Rect topPipe[], SDL_Rect bottomPipe[]);

#endif