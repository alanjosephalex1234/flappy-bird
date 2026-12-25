#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_mixer.h>
#include "background.h"
#include "constants.h"
#include "pipes.h"
#include "bird.h"

bool overlaps(SDL_Rect a, SDL_Rect b);

int main(int argc, char *argv[]){
    SDL_setenv("PULSE_LATENCY_MSEC", "30", 1);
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
    TTF_Font *font = TTF_OpenFont("PressStart2P-Regular.ttf", 24);

    if(font == NULL){
        printf("%s", TTF_GetError());
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow("Flappy Bird", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WINDOW_W, WINDOW_H, SDL_WINDOW_SHOWN);
    
    if(window == NULL){
        printf("Failed to load window!");
        return 1;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    Bird bird = {{200, 150, 75, 50}, 1};
    SDL_Rect topPipe[3];
    SDL_Rect bottomPipe[3];
    SDL_Rect cloud[CLOUD_COUNT] = {{100, 50, 160, 80}, {250, 85, 150, 75}, {410, 40, 180, 90}, {600, 110, 160, 80}, {760, 75, 200, 100}};
    SDL_Rect ground = {0, WINDOW_H - GROUND_H, WINDOW_W, GROUND_H};

    setupPipes(topPipe, bottomPipe);

    bool running = true;
    SDL_Event event;
    int gravity = 1;
    int pipeV = -4;
    int gapY, i;
    bool gameOver = false;
    int score = 0;
    bool passed[PIPE_COUNT] = {false};
    char scoreText[16];
    bool started = false;
    int highscore = 0;
    int groundOffset = 0;
    int cloudV = -1;

    SDL_Texture *texture = IMG_LoadTexture(renderer, "bird.png");
    SDL_Texture *texture2 = IMG_LoadTexture(renderer, "bird2.png");
    SDL_Texture *cloudTexture = IMG_LoadTexture(renderer, "cloud.png");
    Mix_Chunk *flapSound = Mix_LoadWAV("flap.wav");
    Mix_Chunk *pointSound = Mix_LoadWAV("point.wav");
    Mix_Chunk *hitSound = Mix_LoadWAV("hit.wav");
    Mix_VolumeChunk(flapSound, 50);
    Mix_VolumeChunk(pointSound, 50);
    Mix_VolumeChunk(hitSound, 50);

    if(texture == NULL){
        printf("Failed to load texture!");
        return 1;
    }
    if(texture2 == NULL){
        printf("Failed to load texture!");
        return 1;
    }

    SDL_Color white = {255, 255, 255, 255};
    SDL_Rect textRect = {20, 20, 0, 0};
    SDL_Surface *surface = TTF_RenderText_Solid(font, "Game Over! - Press R to retry", white);
    SDL_Texture *overTexture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_Rect overRect = {(WINDOW_W - surface->w) / 2, (WINDOW_H - surface->h) / 2, surface->w, surface->h};
    SDL_FreeSurface(surface);
    surface = TTF_RenderText_Solid(font, "Press Space to Start", white);
    SDL_Texture *startTexture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_Rect startRect = {(WINDOW_W - surface->w) / 2, (WINDOW_H - surface->h) / 2, surface->w, surface->h};
    SDL_FreeSurface(surface);

    FILE *ofile = fopen("highscore.txt", "r");
    if(ofile != NULL){
        fscanf(ofile, "%d", &highscore);
        fclose(ofile);
    }

    while(running){
        while(SDL_PollEvent(&event)){
            if(event.type == SDL_QUIT){
                running = false;
            }
            if(event.type == SDL_KEYDOWN){
                if(event.key.keysym.sym == SDLK_SPACE){
                    bird.VelocityY = -15;
                    started = true;
                    Mix_PlayChannel(-1, flapSound, 0);
                }
                if(event.key.keysym.sym == SDLK_r){
                    setupPipes(topPipe, bottomPipe);
                    bird.square.y = 150;
                    bird.VelocityY = 1;
                    gameOver = false;
                    for(i = 0; i < PIPE_COUNT; i++){
                        passed[i] = false;
                    }
                    score = 0;
                }
            }
        }

        snprintf(scoreText, sizeof(scoreText), "%d Best: %d", score, highscore);
        SDL_Surface *surface = TTF_RenderText_Solid(font, scoreText, white);
        SDL_Texture *textTexture = SDL_CreateTextureFromSurface(renderer, surface);
        textRect.w = surface->w;
        textRect.h = surface->h;
        SDL_FreeSurface(surface);

        if(!gameOver && started){
            for(i = 0; i < PIPE_COUNT; i++){
                if(topPipe[i].x + topPipe[i].w < 0){
                    gapY = (rand() % (MAX_GAP - MIN_GAP + 1)) + MIN_GAP;
                    topPipe[i].x = WINDOW_W;
                    passed[i] = false;
                    bottomPipe[i].x = WINDOW_W;
                    topPipe[i].h = gapY;
                    bottomPipe[i].y = gapY + GAP_H;
                    bottomPipe[i].h = WINDOW_H - (topPipe[i].h + GAP_H);
                }
            }
        }

        SDL_SetRenderDrawColor(renderer, 55, 65, 75, 255);
        SDL_RenderClear(renderer);
        drawBackground(renderer);

        for(i = 0; i < CLOUD_COUNT; i++){
            SDL_RenderCopy(renderer, cloudTexture, NULL, &cloud[i]);
        }

        for(i = 0; i < PIPE_COUNT; i++){
            drawPipe(renderer, topPipe[i], true);
            drawPipe(renderer, bottomPipe[i], false);
        }
        SDL_SetRenderDrawColor(renderer, 222, 190, 120, 255);
        SDL_RenderFillRect(renderer, &ground);
        SDL_SetRenderDrawColor(renderer, 196, 160, 90, 255);
        for(int x = groundOffset; x < WINDOW_W; x += 40){
            SDL_Rect stripe = {x, WINDOW_H - GROUND_H, 20, GROUND_H};
            SDL_RenderFillRect(renderer, &stripe);
        }

        SDL_RenderCopy(renderer, textTexture, NULL, &textRect);
        SDL_DestroyTexture(textTexture);
        if(bird.VelocityY < 0){
            SDL_RenderCopy(renderer, texture, NULL, &bird.square);
        }
        else{
            SDL_RenderCopy(renderer, texture2, NULL, &bird.square);
        }
        if(!started){
            SDL_RenderCopy(renderer, startTexture, NULL, &startRect);
        }
        if(gameOver){
            SDL_RenderCopy(renderer, overTexture, NULL, &overRect);
        }

        if(!gameOver && started){    
            for(i = 0; i < PIPE_COUNT; i++){
                topPipe[i].x += pipeV;
                bottomPipe[i].x += pipeV;
            }
            for(i = 0; i < PIPE_COUNT; i++){
                if(topPipe[i].x+topPipe[i].w < bird.square.x && !passed[i]){
                    score++;
                    Mix_PlayChannel(-1, pointSound, 0);
                    if(score > highscore){
                        highscore = score;
                    }
                    passed[i] = true;
                }
            }
        }

        if(!gameOver){
            groundOffset += pipeV;
            if(groundOffset <= -40){
                groundOffset = 0;
            }

            for( i = 0; i < CLOUD_COUNT; i++){
                cloud[i].x += cloudV;
                if(cloud[i].x + cloud[i].w < 0){
                    cloud[i].x = WINDOW_W;
                }
            }
        }

        SDL_Rect hitbox = {bird.square.x + 8, bird.square.y + 8, bird.square.w - 16, bird.square.h - 16};
        for(i = 0; i < PIPE_COUNT; i++){
            if(overlaps(hitbox, topPipe[i]) || overlaps(hitbox, bottomPipe[i])){
                if(!gameOver){
                    Mix_PlayChannel(-1, hitSound, 0);
                }
                gameOver = true;
            }
        }

        if(!gameOver && started){
            bird.VelocityY += gravity;
            bird.square.y += bird.VelocityY;
            if (bird.square.y + bird.square.h >= WINDOW_H - GROUND_H){
                bird.square.y = WINDOW_H - GROUND_H - bird.square.h;
                bird.VelocityY = 0;
                gameOver = true;
                Mix_PlayChannel(-1, hitSound, 0);
            }
            if(bird.square.y <= 0){
                bird.square.y = 0;
                bird.VelocityY = -bird.VelocityY;
            }
        }

        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }

    FILE *file = fopen("highscore.txt", "w");
    if(file == NULL){
        printf("Failed");
    }
    else{
        fprintf(file, "%d", highscore);
        fclose(file);
    }

    SDL_DestroyTexture(startTexture);
    SDL_DestroyTexture(overTexture);
    SDL_DestroyTexture(texture2);
    SDL_DestroyTexture(texture);
    SDL_DestroyTexture(cloudTexture);
    TTF_CloseFont(font);
    TTF_Quit();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    Mix_FreeChunk(flapSound);
    Mix_FreeChunk(pointSound);
    Mix_FreeChunk(hitSound);
    Mix_CloseAudio();
    SDL_Quit();

    return 0;
}

bool overlaps(SDL_Rect a, SDL_Rect b){
    return !(a.x + a.w <= b.x ||
             b.x + b.w <= a.x ||
             a.y + a.h <= b.y ||
             b.y + b.h <= a.y);
}