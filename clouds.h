#ifndef CLOUDS_H
#define CLOUDS_H

#include <SDL2/SDL.h>
#include "constants.h"

void drawClouds(SDL_Renderer *renderer, SDL_Texture *cloudTexture, SDL_Rect cloud[]);
void updateClouds(SDL_Rect cloud[]);

#endif