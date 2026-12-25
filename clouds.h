/*
 * The clouds drifting across the sky.
 *
 * The array of clouds lives in main.c and must hold CLOUD_COUNT rectangles.
 * All clouds share one image, stretched to fit each rectangle.
 */
#ifndef CLOUDS_H
#define CLOUDS_H

#include <SDL2/SDL.h>

// Draws every cloud. Call this before the pipes so clouds sit behind them.
void drawClouds(SDL_Renderer *renderer, SDL_Texture *cloudTexture, SDL_Rect cloud[]);

// Moves every cloud one step, wrapping those that leave the screen.
void updateClouds(SDL_Rect cloud[]);

#endif