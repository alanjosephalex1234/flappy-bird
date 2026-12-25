/*
 * The pipes: placing them at the start of a round and drawing them.
 *
 * Pipes come in pairs. topPipe[i] hangs from the top of the window and
 * bottomPipe[i] rises from the bottom, with a gap of GAP_H between them.
 */
#ifndef PIPES_H
#define PIPES_H

#include <stdbool.h>
#include <SDL2/SDL.h>

// Puts every pair at its starting position with a random gap.
// Both arrays must hold PIPE_COUNT rectangles.
void setupPipes(SDL_Rect topPipe[], SDL_Rect bottomPipe[]);

// Draws one pipe. isTop decides which end gets the cap.
void drawPipe(SDL_Renderer *renderer, SDL_Rect pipe, bool isTop);

#endif