/*
 * constants.h
 *
 * Every setting in one place, so the game can be tuned without hunting
 * through the code. Sizes are in pixels, speeds in pixels per frame.
 */
#ifndef CONSTANTS_H
#define CONSTANTS_H

/* ----- Window ----- */
#define WINDOW_W 800
#define WINDOW_H 660
#define GROUND_H 60               /* ground takes up the bottom of the window */

/* ----- Pipes ----- */
#define PIPE_COUNT 3              /* pairs that get recycled */
#define PIPE_W 100
#define PIPE_X WINDOW_W           /* first pair starts at the right edge */
#define SPACING 300               /* from one pair to the next */
#define GAP_H 250                 /* opening the bird flies through */
#define MIN_GAP 50                /* highest the top of the opening can be */
#define MAX_GAP 320               /* lowest the top of the opening can be */
#define PIPE_V (-4)               /* negative = moving left; ground uses it too */

/* ----- Clouds ----- */
#define CLOUD_COUNT 5             /* must match the cloud positions in main.c */
#define CLOUD_V (-1)              /* slower than the pipes, so they seem far away */

#endif