#pragma once

#include <SDL3/SDL.h>

class Ball
{
    float vx, vy;
    SDL_FRect rect;

public:
    SDL_Texture *texture = nullptr;
    float ax, ay;

    Ball(float x, float y, float width, float height, SDL_Texture *tex)
        : vx(0), vy(0), ax(0), ay(0), rect{x, y, width, height}, texture(tex) {}

    void update(float dt, bool inputs[] = nullptr);
    void render(SDL_Renderer *renderer);
};