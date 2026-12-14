#include "../include/ball.h"
#include "../include/Constants.h"
#include <cmath>

void Ball::update(float dt, bool inputs[]) // w a s d space lmb rmb
{
    // Apply WASD acceleration, normalizing diagonals so they aren't faster.
    ax = (inputs[3] ? 1.0f : 0.0f) - (inputs[1] ? 1.0f : 0.0f);
    ay = (inputs[2] ? 1.0f : 0.0f) - (inputs[0] ? 1.0f : 0.0f);
    const float inputLength = std::sqrt(ax * ax + ay * ay);
    if (inputLength > 0.0f)
    {
        ax /= inputLength;
        ay /= inputLength;
    }

    vx += ax * Constants::kBallAcceleration * dt;
    vy += ay * Constants::kBallAcceleration * dt;

    vx *= std::pow(Constants::kFriction, dt);
    vy *= std::pow(Constants::kFriction, dt);

    const float speed = std::sqrt(vx * vx + vy * vy);
    if (speed > Constants::kBallMaxSpeed)
    {
        vx = vx / speed * Constants::kBallMaxSpeed;
        vy = vy / speed * Constants::kBallMaxSpeed;
    }

    rect.x += vx * dt;
    rect.y += vy * dt;

    ax = 0.0f;
    ay = 0;
}

void Ball::render(SDL_Renderer *renderer)
{
    SDL_RenderTexture(renderer, texture, nullptr, &rect);
}
