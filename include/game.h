#pragma once

#include <SDL3/SDL.h>
#include "Matrix.h"
#include "RGB.h"
#include "Constants.h"
#include "Ball.h"

namespace Game
{
    class Game
    {
    private:
        SDL_Window *window = nullptr;
        SDL_Renderer *renderer = nullptr;
        bool sdlInitialized = false;
        bool running = true;

        float dt = 0.0f;

        Ball *ball = nullptr;

        SDL_Texture *textures[Constants::kTextures] = {nullptr};

        void handleEvents();
        void update();
        void render();
        void cleanup();
        float getDeltaTime();

    public:
        Game(const Game &) = delete;
        Game &operator=(const Game &) = delete;

        Game() = default;

        ~Game();

        bool init(Matrix<RGBA> *matrices[], int numTextures);
        bool run();
    };
}
