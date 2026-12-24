#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>
#include <SDL2/SDL_ttf.h>

#define PIPE_X 800
#define PIPE_W 100
#define GAP_H 250
#define SPACING 300
#define MIN_GAP 50
#define MAX_GAP 320
#define PIPE_COUNT 3

bool overlaps(SDL_Rect a, SDL_Rect b);
void drawPipe(SDL_Renderer *renderer, SDL_Rect pipe, bool isTop);
void drawBackground(SDL_Renderer *renderer);
void setupPipes(SDL_Rect topPipe[], SDL_Rect bottomPipe[]);

int main(int argc, char *argv[]){
    srand(time(NULL));

    if(SDL_Init(SDL_INIT_VIDEO) == 0){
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
    TTF_Font *font = TTF_OpenFont("font.ttf", 36);

    if(font == NULL){
        printf("%s", TTF_GetError());
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow("Flappy Bird", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 800, 600, SDL_WINDOW_SHOWN);
    
    if(window == NULL){
        printf("Failed to load window!");
        return 1;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    SDL_Rect square = {200, 150, 75, 50};
    SDL_Rect topPipe[3];
    SDL_Rect bottomPipe[3];

    setupPipes(topPipe, bottomPipe);

    bool running = true;
    SDL_Event event;
    int VelocityY = 1;
    int gravity = 1;
    int pipeV = -4;
    int gapY, i;
    bool gameOver = false;
    int score = 0;
    bool passed[PIPE_COUNT] = {false};
    char scoreText[16];

    SDL_Texture *texture = IMG_LoadTexture(renderer, "bird.png");

    if(texture == NULL){
        printf("Failed to load texture!");
        return 1;
    }

    SDL_Color white = {255, 255, 255, 255};
    SDL_Rect textRect = {20, 20, 0, 0};
    SDL_Surface *surface = TTF_RenderText_Blended(font, "Game Over! - Press R", white);
    SDL_Texture *overTexture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_Rect overRect = {(800 - surface->w) / 2, (600 - surface->h) / 2, surface->w, surface->h};
    SDL_FreeSurface(surface);

    while(running){
        while(SDL_PollEvent(&event)){
            if(event.type == SDL_QUIT){
                running = false;
            }
            if(event.type == SDL_KEYDOWN){
                if(event.key.keysym.sym == SDLK_SPACE && !gameOver){
                    VelocityY = -15;
                }
                if(event.key.keysym.sym == SDLK_r){
                    setupPipes(topPipe, bottomPipe);
                    square.y = 150;
                    VelocityY = 1;
                    gameOver = false;
                    for(i = 0; i < PIPE_COUNT; i++){
                        passed[i] = false;
                    }
                    score = 0;
                }
            }
        }

        snprintf(scoreText, sizeof(scoreText), "%d", score);
        SDL_Surface *surface = TTF_RenderText_Blended(font, scoreText, white);
        SDL_Texture *textTexture = SDL_CreateTextureFromSurface(renderer, surface);
        textRect.w = surface->w;
        textRect.h = surface->h;
        SDL_FreeSurface(surface);

        if(!gameOver){
            for(i = 0; i < PIPE_COUNT; i++){
                if(topPipe[i].x + topPipe[i].w < 0){
                    gapY = (rand() % (MAX_GAP - MIN_GAP + 1)) + MIN_GAP;
                    topPipe[i].x = 800;
                    passed[i] = false;
                    bottomPipe[i].x = 800;
                    topPipe[i].h = gapY;
                    bottomPipe[i].y = gapY + GAP_H;
                    bottomPipe[i].h = 600 - (topPipe[i].h + GAP_H);
                }
            }
        }

        SDL_SetRenderDrawColor(renderer, 55, 65, 75, 255);
        SDL_RenderClear(renderer);
        drawBackground(renderer);

        for(i = 0; i < PIPE_COUNT; i++){
            drawPipe(renderer, topPipe[i], true);
            drawPipe(renderer, bottomPipe[i], false);
        }

        SDL_RenderCopy(renderer, textTexture, NULL, &textRect);
        SDL_DestroyTexture(textTexture);
        SDL_RenderCopy(renderer, texture, NULL, &square);
        if(gameOver){
            SDL_RenderCopy(renderer, overTexture, NULL, &overRect);
        }

        if(!gameOver){    
            for(i = 0; i < PIPE_COUNT; i++){
                topPipe[i].x += pipeV;
                bottomPipe[i].x += pipeV;
            }
            for(i = 0; i < PIPE_COUNT; i++){
                if(topPipe[i].x+topPipe[i].w < square.x && !passed[i]){
                    score++;
                    printf("%d\n", score);
                    passed[i] = true;
                }
            }
        }

        for(i = 0; i < PIPE_COUNT; i++){
            if(overlaps(square, topPipe[i]) || overlaps(square, bottomPipe[i])){
                gameOver = true;
            }
        }

        if(!gameOver){
            VelocityY += gravity;
            square.y += VelocityY;
            if (square.y + square.h >= 600){
                square.y = 600 - square.h;
                VelocityY = 0;
                gameOver = true;
            }
            if(square.y <= 0){
                square.y = 0;
                VelocityY = -VelocityY;
            }
        }

        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }

    SDL_DestroyTexture(overTexture);
    SDL_DestroyTexture(texture);
    TTF_CloseFont(font);
    TTF_Quit();

    return 0;
}

void setupPipes(SDL_Rect topPipe[], SDL_Rect bottomPipe[]){

    int gapY;
    int i;

    for(i = 0; i < PIPE_COUNT; i++){
        gapY = (rand() % (MAX_GAP - MIN_GAP + 1)) + MIN_GAP;

        topPipe[i].x = PIPE_X + (i * SPACING);
        topPipe[i].y = 0;
        topPipe[i].w = PIPE_W;
        topPipe[i].h = gapY;

        bottomPipe[i].x = PIPE_X + (i * SPACING);
        bottomPipe[i].y = gapY + GAP_H;
        bottomPipe[i].w = PIPE_W;
        bottomPipe[i].h = 600 - (topPipe[i].h + GAP_H);
    }
}

void drawBackground(SDL_Renderer *renderer){
    int r, g, b, rb, rt, gb, gt, bb, bt;
    rb = 200; rt = 80; gb = 230; gt = 160; bb = 245; bt = 230;
    for(int i = 0; i < 600; i++){
        r = rt + (rb - rt) * i / 600;
        g = gt + (gb - gt) * i / 600;
        b = bt + (bb - bt) * i / 600;
        SDL_SetRenderDrawColor(renderer, r, g, b, SDL_ALPHA_OPAQUE);
        SDL_RenderDrawLine(renderer, 0, i, 800, i);
    }
}

void drawPipe(SDL_Renderer *renderer, SDL_Rect pipe, bool isTop){

    SDL_Rect cap = {pipe.x, 0, pipe.w, 30};
    if(isTop){
        cap.y = pipe.h - 30;
    }
    else{
        cap.y = pipe.y;
    }

    pipe.x += 5;
    pipe.w -= 10;

    SDL_SetRenderDrawColor(renderer, 44, 176, 26, 255);
    SDL_RenderFillRect(renderer, &pipe);

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderDrawRect(renderer, &pipe);

    SDL_SetRenderDrawColor(renderer, 0, 100, 0, 255);
    SDL_RenderFillRect(renderer, &cap);

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderDrawRect(renderer, &cap);
}

bool overlaps(SDL_Rect a, SDL_Rect b){
    return !(a.x + a.w <= b.x ||
             b.x + b.w <= a.x ||
             a.y + a.h <= b.y ||
             b.y + b.h <= a.y);
}