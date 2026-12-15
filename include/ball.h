#pragma once

#include <SDL3/SDL.h>
#include <array>

class Ball
{
    static constexpr int kTrailLength = 20;
    static constexpr float kTrailSampleInterval = 0.015f; // 15 ms

    float vx, vy;
    SDL_FRect rect;

    std::array<SDL_FRect, kTrailLength> trail{};
    int trailCount = 0;
    int trailOldest = 0;
    float trailTimer = 0.0f;

    void updateTrail(float dt);
    void renderTrail(SDL_Renderer *renderer) const;

public:
    SDL_Texture *texture = nullptr;
    float ax, ay;

    Ball(float x, float y, float width, float height, SDL_Texture *tex)
        : vx(0), vy(0), rect{x, y, width, height}, texture(tex), ax(0), ay(0) {}

    void update(float dt, bool inputs[] = nullptr);
    void render(SDL_Renderer *renderer);
    void resetTrail();
};
