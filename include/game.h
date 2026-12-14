#pragma once

#include <SDL3/SDL.h>
#include "Matrix.h"
#include "RGB.h"

namespace Game
{
    class Game
    {
    private:
        SDL_Window *window = nullptr;
        SDL_Renderer *renderer = nullptr;
        bool sdlInitialized = false;
        bool running = true;

        SDL_Texture *textures[1] = {nullptr};

        void handleEvents();
        void update();
        void render();
        void cleanup();

    public:
        ~Game();

        bool init(SDL_Texture *textures[], Matrix<RGB> *matrices[], int numTextures);
        bool run();
    };
}
