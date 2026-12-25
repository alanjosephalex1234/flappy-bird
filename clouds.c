#include "clouds.h"
#include "constants.h"

void drawClouds(SDL_Renderer *renderer, SDL_Texture *cloudTexture, SDL_Rect cloud[]){
    for(int i = 0; i < CLOUD_COUNT; i++){
        SDL_RenderCopy(renderer, cloudTexture, NULL, &cloud[i]);
    }
}

void updateClouds(SDL_Rect cloud[]){
    for(int i = 0; i < CLOUD_COUNT; i++){
        // Slower than the pipes, which makes the clouds seem far away.
        cloud[i].x += CLOUD_V;

        // Once the right edge is off the left side, start again
        // just beyond the right side of the window.
        if(cloud[i].x + cloud[i].w < 0){
            cloud[i].x = WINDOW_W;
        }
    }
}