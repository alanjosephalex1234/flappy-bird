/*
 * background.h
 *
 * The sky behind everything else.
 */
#ifndef BACKGROUND_H
#define BACKGROUND_H

#include <SDL2/SDL.h>

/* Paints the sky gradient over the whole window.
 * Call it first each frame, so everything else is drawn on top of it. */
void drawBackground(SDL_Renderer *renderer);

#endif