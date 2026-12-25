/*
 * ground.h
 *
 * The scrolling strip of ground at the bottom of the window.
 */

/* Named GROUND_MODULE_H because GROUND_H is already the ground's height
 * in constants.h, and the two would clash. */
#ifndef GROUND_MODULE_H
#define GROUND_MODULE_H

#include <SDL2/SDL.h>

/* Draws the ground, with its stripes shifted sideways by offset. */
void drawGround(SDL_Renderer *renderer, int offset);

/* Moves the stripes one frame to the left.
 * Takes a pointer so it can change the caller's offset, not a copy of it. */
void updateGround(int *offset);

#endif