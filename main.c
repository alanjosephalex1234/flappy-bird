/*
 * Flappy Bird clone written in C with SDL2.
 *
 * main.c sets everything up, runs the game loop and cleans up.
 * Each frame has three stages: handle input, update the game, draw it.
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_mixer.h>

#include "background.h"
#include "bird.h"
#include "clouds.h"
#include "constants.h"
#include "ground.h"
#include "pipes.h"

bool overlaps(SDL_Rect a, SDL_Rect b);
void saveHighscore(int highscore);

int main(int argc, char *argv[]){

    /* ---------- Start up the libraries ---------- */

    // Ask for a smaller audio buffer to reduce sound delay under WSL.
    // This has to be set before the audio system starts.
    SDL_setenv("PULSE_LATENCY_MSEC", "30", 1);

    // Seed the random numbers so the pipe gaps differ on every run.
    srand(time(NULL));

    if(SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) == 0){
        printf("Success!\n");
    }
    else{
        printf("Failed!\n");
        return 1;
    }
    if(TTF_Init() == 0){
        printf("Success!\n");
    }
    else{
        printf("Failure!\n");
        return 1;
    }
    if(Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 256) != 0){
        printf("%s\n", Mix_GetError());
        return 1;
    }

    /* ---------- Window and renderer ---------- */

    SDL_Window *window = SDL_CreateWindow("Flappy Bird", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WINDOW_W, WINDOW_H, SDL_WINDOW_SHOWN);
    if(window == NULL){
        printf("Failed to load window!");
        return 1;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    /* ---------- Load images, sounds and the font ---------- */

    // The bird has two frames: one while rising, one while falling.
    SDL_Texture *birdRisingTexture = IMG_LoadTexture(renderer, "bird.png");
    SDL_Texture *birdFallingTexture = IMG_LoadTexture(renderer, "bird2.png");
    SDL_Texture *cloudTexture = IMG_LoadTexture(renderer, "cloud.png");

    if(birdRisingTexture == NULL || birdFallingTexture == NULL){
        printf("Failed to load texture!");
        return 1;
    }

    Mix_Chunk *flapSound = Mix_LoadWAV("flap.wav");
    Mix_Chunk *pointSound = Mix_LoadWAV("point.wav");
    Mix_Chunk *hitSound = Mix_LoadWAV("hit.wav");

    // Volume ranges from 0 to 128.
    Mix_VolumeChunk(flapSound, 50);
    Mix_VolumeChunk(pointSound, 50);
    Mix_VolumeChunk(hitSound, 50);

    TTF_Font *font = TTF_OpenFont("PressStart2P-Regular.ttf", 24);
    if(font == NULL){
        printf("%s", TTF_GetError());
        return 1;
    }

    /* ---------- Text that never changes ---------- */

    // These two messages are turned into textures once, not every frame.
    SDL_Color white = {255, 255, 255, 255};

    SDL_Surface *textSurface = TTF_RenderText_Solid(font, "Game Over! - Press R to retry", white);
    SDL_Texture *overTexture = SDL_CreateTextureFromSurface(renderer, textSurface);
    SDL_Rect overRect = {(WINDOW_W - textSurface->w) / 2, (WINDOW_H - textSurface->h) / 2, textSurface->w, textSurface->h};
    SDL_FreeSurface(textSurface);

    textSurface = TTF_RenderText_Solid(font, "Press Space to Start", white);
    SDL_Texture *startTexture = SDL_CreateTextureFromSurface(renderer, textSurface);
    SDL_Rect startRect = {(WINDOW_W - textSurface->w) / 2, (WINDOW_H - textSurface->h) / 2, textSurface->w, textSurface->h};
    SDL_FreeSurface(textSurface);

    /* ---------- Game state ---------- */

    // Bird: its rectangle (x, y, width, height), then its vertical velocity.
    Bird bird = {{200, 150, 75, 50}, 1};
    int gravity = 1;    // added to the velocity every frame

    // Pipes come in pairs: topPipe[i] sits above bottomPipe[i].
    SDL_Rect topPipe[PIPE_COUNT];
    SDL_Rect bottomPipe[PIPE_COUNT];
    bool passed[PIPE_COUNT] = {false};    // has this pair been scored?
    setupPipes(topPipe, bottomPipe);

    // Scenery
    SDL_Rect cloud[CLOUD_COUNT] = {{100, 50, 160, 80}, {250, 85, 150, 75}, {410, 40, 180, 90}, {600, 110, 160, 80}, {760, 75, 200, 100}};
    int groundOffset = 0;    // how far the ground stripes have scrolled

    // Score
    int score = 0;
    int highscore = 0;
    char scoreText[16];
    SDL_Rect scoreRect = {20, 20, 0, 0};    // size is set from the text

    // Flow of the game
    bool running = true;     // false once the window is closed
    bool started = false;    // true after the first flap
    bool gameOver = false;
    SDL_Event event;

    // Load the saved high score. On the first run there is no file yet,
    // so the high score simply stays at 0.
    FILE *loadFile = fopen("highscore.txt", "r");
    if(loadFile != NULL){
        fscanf(loadFile, "%d", &highscore);
        fclose(loadFile);
    }

    /* ---------- Game loop ---------- */

    while(running){

        /* ----- 1. Input ----- */

        while(SDL_PollEvent(&event)){
            if(event.type == SDL_QUIT){
                running = false;
            }
            if(event.type == SDL_KEYDOWN){
                // Space: flap (the first flap also starts the game)
                if(event.key.keysym.sym == SDLK_SPACE && !gameOver && !event.key.repeat){
                    bird.VelocityY = -15;    // negative means upwards
                    started = true;
                    Mix_PlayChannel(-1, flapSound, 0);
                }
                // R: reset the round, keeping the high score
                if(event.key.keysym.sym == SDLK_r){
                    setupPipes(topPipe, bottomPipe);
                    bird.square.y = 150;
                    bird.VelocityY = 1;
                    gameOver = false;
                    score = 0;
                    for(int i = 0; i < PIPE_COUNT; i++){
                        passed[i] = false;
                    }
                }
            }
        }

        /* ----- 2. Update ----- */

        if(!gameOver && started){
            for(int i = 0; i < PIPE_COUNT; i++){
                // Reuse a pair that has left the screen: send it back
                // to the right edge with a new random gap.
                if(topPipe[i].x + topPipe[i].w < 0){
                    int gapY = (rand() % (MAX_GAP - MIN_GAP + 1)) + MIN_GAP;
                    topPipe[i].x += PIPE_COUNT * SPACING;
                    topPipe[i].h = gapY;
                    bottomPipe[i].x = topPipe[i].x;
                    bottomPipe[i].y = gapY + GAP_H;
                    bottomPipe[i].h = WINDOW_H - (gapY + GAP_H);
                    passed[i] = false;
                }

                topPipe[i].x += PIPE_V;
                bottomPipe[i].x += PIPE_V;

                // One point once the pipe is completely behind the bird.
                if(topPipe[i].x + topPipe[i].w < bird.square.x && !passed[i]){
                    passed[i] = true;
                    score++;
                    Mix_PlayChannel(-1, pointSound, 0);
                    if(score > highscore){
                        highscore = score;
                    }
                }
            }
        }

        // Scenery also moves on the start screen, but freezes on game over.
        if(!gameOver){
            updateGround(&groundOffset);
            updateClouds(cloud);
        }

        // The hitbox is a little smaller than the image, because the
        // corners of the bird's rectangle are empty space.
        SDL_Rect hitbox = {bird.square.x + 4, bird.square.y + 4, bird.square.w - 8, bird.square.h - 8};
        for(int i = 0; i < PIPE_COUNT; i++){
            if(overlaps(hitbox, topPipe[i]) || overlaps(hitbox, bottomPipe[i])){
                // The bird stays overlapping after a crash, so this check
                // makes the sound play only once.
                if(!gameOver){
                    saveHighscore(highscore);
                    Mix_PlayChannel(-1, hitSound, 0);
                }
                gameOver = true;
            }
        }

        if(!gameOver && started){
            // Apply gravity to the velocity BEFORE moving the bird.
            bird.VelocityY += gravity;
            bird.square.y += bird.VelocityY;

            // Floor: hitting the ground ends the game.
            if(bird.square.y + bird.square.h >= WINDOW_H - GROUND_H){
                bird.square.y = WINDOW_H - GROUND_H - bird.square.h;
                bird.VelocityY = 0;
                if(!gameOver){
                    saveHighscore(highscore);
                }
                gameOver = true;
                Mix_PlayChannel(-1, hitSound, 0);
            }
            // Ceiling: hitting the ceiling ends the game
            if(bird.square.y <= 0){
                bird.square.y = 0;
                if(!gameOver){
                    saveHighscore(highscore);
                }
                gameOver = true;
                Mix_PlayChannel(-1, hitSound, 0);
            }
        }

        /* ----- 3. Draw (back to front: later things cover earlier ones) ----- */

        SDL_SetRenderDrawColor(renderer, 55, 65, 75, 255);
        SDL_RenderClear(renderer);

        drawBackground(renderer);
        drawClouds(renderer, cloudTexture, cloud);
        for(int i = 0; i < PIPE_COUNT; i++){
            drawPipe(renderer, topPipe[i], true);
            drawPipe(renderer, bottomPipe[i], false);
        }
        drawGround(renderer, groundOffset);

        // The score changes, so its texture is made and destroyed each frame.
        snprintf(scoreText, sizeof(scoreText), "%d Best: %d", score, highscore);
        SDL_Surface *scoreSurface = TTF_RenderText_Solid(font, scoreText, white);
        SDL_Texture *scoreTexture = SDL_CreateTextureFromSurface(renderer, scoreSurface);
        scoreRect.w = scoreSurface->w;
        scoreRect.h = scoreSurface->h;
        SDL_FreeSurface(scoreSurface);
        SDL_RenderCopy(renderer, scoreTexture, NULL, &scoreRect);
        SDL_DestroyTexture(scoreTexture);

        if(bird.VelocityY < 0){
            SDL_RenderCopy(renderer, birdRisingTexture, NULL, &bird.square);
        }
        else{
            SDL_RenderCopy(renderer, birdFallingTexture, NULL, &bird.square);
        }

        if(!started){
            SDL_RenderCopy(renderer, startTexture, NULL, &startRect);
        }
        if(gameOver){
            SDL_RenderCopy(renderer, overTexture, NULL, &overRect);
        }

        SDL_RenderPresent(renderer);
        SDL_Delay(16);    // about 60 frames per second
    }

    saveHighscore(highscore);

    /* ---------- Clean up, roughly in reverse order of creation ---------- */

    SDL_DestroyTexture(startTexture);
    SDL_DestroyTexture(overTexture);
    TTF_CloseFont(font);

    Mix_FreeChunk(flapSound);
    Mix_FreeChunk(pointSound);
    Mix_FreeChunk(hitSound);

    SDL_DestroyTexture(cloudTexture);
    SDL_DestroyTexture(birdFallingTexture);
    SDL_DestroyTexture(birdRisingTexture);

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    Mix_CloseAudio();
    TTF_Quit();
    SDL_Quit();

    return 0;
}

// True if the two rectangles overlap. It checks the four ways they could
// be apart (left, right, above, below) and returns the opposite.
bool overlaps(SDL_Rect a, SDL_Rect b){
    return !(a.x + a.w <= b.x ||
             b.x + b.w <= a.x ||
             a.y + a.h <= b.y ||
             b.y + b.h <= a.y);
}

    /* ---------- Save the high score ---------- */
void saveHighscore(int highscore){

    FILE *saveFile = fopen("highscore.txt", "w");
    if(saveFile == NULL){
        printf("Failed");
    }
    else{
        fprintf(saveFile, "%d", highscore);
        fclose(saveFile);
    }
}