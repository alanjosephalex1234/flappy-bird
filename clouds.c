#include "clouds.h"
#include "constants.h"

void drawClouds(SDL_Renderer *renderer, SDL_Texture *cloudTexture, SDL_Rect cloud[]){
    for(int i = 0; i < CLOUD_COUNT; i++){
        SDL_RenderCopy(renderer, cloudTexture, NULL, &cloud[i]);
    }
}

void updateClouds(SDL_Rect cloud[]){
    for(int i = 0; i < CLOUD_COUNT; i++){
        cloud[i].x += CLOUD_V;
         if(cloud[i].x + cloud[i].w < 0){
            cloud[i].x = WINDOW_W;
        }
    }
}