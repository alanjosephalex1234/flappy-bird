#ifndef GROUND_MODULE_H
#define GROUND_MODULE_H

#include <SDL2/SDL.h>

void drawGround(SDL_Renderer *renderer, int offset);
void updateGround(int *offset);

#endif