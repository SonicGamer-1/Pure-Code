#include "../include/ball.h"

void Ball::update(float dt)
{
    vx += ax;
    vy += ay;

    rect.x += vx * dt;
    rect.y += vy * dt;

    ax = 0;
    ay = 0;
}

void Ball::render(SDL_Renderer *renderer)
{
    SDL_RenderTexture(renderer, texture, nullptr, &rect);
}
