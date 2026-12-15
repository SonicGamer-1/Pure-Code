#include "../include/ball.h"
#include "../include/Constants.h"
#include <cmath>

void Ball::update(float dt, bool inputs[]) // w a s d space lmb rmb
{
    // Guard against nullptr since inputs defaults to nullptr in ball.h
    if (inputs != nullptr)
    {
        ax = (inputs[3] ? 1.0f : 0.0f) - (inputs[1] ? 1.0f : 0.0f);
        ay = (inputs[2] ? 1.0f : 0.0f) - (inputs[0] ? 1.0f : 0.0f);

        const float inputLength = std::sqrt(ax * ax + ay * ay);
        if (inputLength > 0.0f)
        {
            ax /= inputLength;
            ay /= inputLength;
        }
    }
    else
    {
        ax = 0.0f;
        ay = 0.0f;
    }

    vx += ax * Constants::kBallAcceleration * dt;
    vy += ay * Constants::kBallAcceleration * dt;

    const float damping = std::pow(Constants::kFriction, dt);
    vx *= damping;
    vy *= damping;

    const float speed = std::sqrt(vx * vx + vy * vy);
    if (speed > Constants::kBallMaxSpeed)
    {
        vx = (vx / speed) * Constants::kBallMaxSpeed;
        vy = (vy / speed) * Constants::kBallMaxSpeed;
    }
    else if (speed < 1.0f && ax == 0.0f && ay == 0.0f)
    {
        // Snap tiny residual velocities to zero so exponential friction fully stops
        vx = 0.0f;
        vy = 0.0f;
    }

    rect.x += vx * dt;
    rect.y += vy * dt;

    updateTrail(dt);

    ax = 0.0f;
    ay = 0.0f;
}

void Ball::updateTrail(float dt)
{
    trailTimer += dt;
    while (trailTimer >= kTrailSampleInterval)
    {
        trailTimer -= kTrailSampleInterval;

        if (trailCount < kTrailLength)
        {
            trail[trailCount++] = rect;
        }
        else
        {
            trail[trailOldest] = rect;
            trailOldest = (trailOldest + 1) % kTrailLength;
        }
    }
}

void Ball::render(SDL_Renderer *renderer)
{
    renderTrail(renderer);
    SDL_RenderTexture(renderer, texture, nullptr, &rect);
}

void Ball::renderTrail(SDL_Renderer *renderer) const
{
    if (trailCount <= 1 || texture == nullptr)
    {
        return;
    }

    for (int i = 0; i < trailCount - 1; ++i)
    {
        const int index = (trailCount < kTrailLength)
                              ? i
                              : (trailOldest + i) % kTrailLength;

        const float life = static_cast<float>(i + 1) / static_cast<float>(trailCount);
        const float sizeScale = 0.25f + 0.65f * life;

        SDL_FRect ghost = trail[index];
        ghost.w *= sizeScale;
        ghost.h *= sizeScale;
        ghost.x += (trail[index].w - ghost.w) * 0.5f;
        ghost.y += (trail[index].h - ghost.h) * 0.5f;

        const Uint8 alpha = static_cast<Uint8>(20.0f + 95.0f * life);
        SDL_SetTextureAlphaMod(texture, alpha);
        SDL_RenderTexture(renderer, texture, nullptr, &ghost);
    }

    SDL_SetTextureAlphaMod(texture, 255);
}

void Ball::resetTrail()
{
    trailCount = 0;
    trailOldest = 0;
    trailTimer = 0.0f;
}
