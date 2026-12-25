/*
 * bird.h
 *
 * Everything the game needs to remember about the bird.
 */
#ifndef BIRD_H
#define BIRD_H

#include <SDL2/SDL.h>

typedef struct{
    SDL_Rect square;  /* position and size on screen */
    int VelocityY;    /* vertical speed: negative is up, positive is down */
} Bird;

#endif