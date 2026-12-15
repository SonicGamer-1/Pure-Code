#include "../include/include.h"
#include <SDL3/SDL.h>
#include <cstdint>
#include <cstring>
#include <stdexcept>
#include <string>

namespace SDLHelper
{

    void matrixToTexture(SDL_Renderer *renderer, const Matrix<RGBA> &matrix, SDL_Texture *&texture)
    {
        if (renderer == nullptr)
        {
            throw std::invalid_argument("Renderer must not be null");
        }
        if (texture != nullptr)
        {
            throw std::invalid_argument("Texture must be empty (nullptr)");
        }
        if (matrix.width() == 0 || matrix.height() == 0)
        {
            throw std::invalid_argument("Matrix dimensions must be greater than zero");
        }

        const int width = static_cast<int>(matrix.width());
        const int height = static_cast<int>(matrix.height());

        // Create the texture using the matrix's dimensions
        texture = SDL_CreateTexture(
            renderer,
            SDL_PIXELFORMAT_RGBA8888,
            SDL_TEXTUREACCESS_STREAMING,
            width,
            height);

        if (texture == nullptr)
        {
            throw std::runtime_error("Failed to create texture: " + std::string(SDL_GetError()));
        }

        void *pixels = nullptr;
        int pitch = 0;
        if (!SDL_LockTexture(texture, nullptr, &pixels, &pitch))
        {
            SDL_DestroyTexture(texture);
            texture = nullptr;
            throw std::runtime_error("Failed to lock texture: " + std::string(SDL_GetError()));
        }

        const SDL_PixelFormatDetails *fmtDetails = SDL_GetPixelFormatDetails(texture->format);
        if (!fmtDetails)
        {
            SDL_UnlockTexture(texture);
            SDL_DestroyTexture(texture);
            texture = nullptr;
            throw std::runtime_error("Failed to get pixel format details: " + std::string(SDL_GetError()));
        }

        auto *dstBytes = static_cast<std::uint8_t *>(pixels);
        const RGBA *srcData = matrix.dataPtr();

        for (int y = 0; y < height; ++y)
        {
            auto *dstRow = reinterpret_cast<Uint32 *>(dstBytes + y * pitch);
            const RGBA *srcRow = srcData + y * width;
            for (int x = 0; x < width; ++x)
            {
                dstRow[x] = SDL_MapRGBA(fmtDetails, nullptr,
                                        srcRow[x].r, srcRow[x].g, srcRow[x].b, srcRow[x].a);
            }
        }

        SDL_UnlockTexture(texture);
    }

}

namespace Game
{
    Game::~Game()
    {
        cleanup();
    }

    bool Game::init(Matrix<RGBA> *matrices[], int numTextures)
    {
        if (!SDL_Init(SDL_INIT_VIDEO))
        {
            SDL_Log("SDL_Init failed: %s", SDL_GetError());
            return false;
        }
        sdlInitialized = true;

        window = SDL_CreateWindow("Game", Constants::kWindowSize, Constants::kWindowSize, 0);
        if (window == nullptr)
        {
            SDL_Log("SDL_CreateWindow failed: %s", SDL_GetError());
            return false;
        }

        renderer = SDL_CreateRenderer(window, nullptr);
        if (renderer == nullptr)
        {
            SDL_Log("SDL_CreateRenderer failed: %s", SDL_GetError());
            return false;
        }

        for (int i = 0; i < numTextures; ++i)
        {
            if (matrices[i] == nullptr)
            {
                continue; // Skip null matrices
            }
            SDLHelper::matrixToTexture(renderer, *matrices[i], textures[i]);
            SDL_SetTextureScaleMode(textures[i], SDL_ScaleMode::SDL_SCALEMODE_NEAREST);
            Game::Game::textures[i] = textures[i];
        }

        SDL_SetTextureBlendMode(textures[1], SDL_BLENDMODE_BLEND);
        SDL_SetTextureScaleMode(textures[1], SDL_ScaleMode::SDL_SCALEMODE_LINEAR);
        ball = new Ball((Constants::kWindowSize - Constants::kBallSize) / 2.0f,
                        (Constants::kWindowSize - Constants::kBallSize) / 2.0f,
                        Constants::kBallSize, Constants::kBallSize, textures[1]);

        return true;
    }

    void Game::handleEvents()
    {
        SDL_Event event;
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
            {
                running = false;
            }
        }
    }

    void Game::update()
    {
        const bool *keyboardState = SDL_GetKeyboardState(nullptr);
        bool inputs[7] = {false}; // w a s d space lmb rmb
        inputs[0] = keyboardState[SDL_SCANCODE_W];
        inputs[1] = keyboardState[SDL_SCANCODE_A];
        inputs[2] = keyboardState[SDL_SCANCODE_S];
        inputs[3] = keyboardState[SDL_SCANCODE_D];
        inputs[4] = keyboardState[SDL_SCANCODE_SPACE];
        inputs[5] = SDL_GetMouseState(nullptr, nullptr) & SDL_BUTTON_MASK(SDL_BUTTON_LEFT);
        inputs[6] = SDL_GetMouseState(nullptr, nullptr) & SDL_BUTTON_MASK(SDL_BUTTON_RIGHT);

        ball->update(dt, inputs);
        SDL_Log("Frame Rate: %.2f FPS", 1.0f / dt);
    }

    void Game::render()
    {
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        SDL_RenderTexture(renderer, textures[0], nullptr, nullptr);
        ball->render(renderer);
        SDL_RenderPresent(renderer);
    }

    float Game::getDeltaTime()
    {
        static Uint64 lastTime = SDL_GetTicksNS();
        const Uint64 currentTime = SDL_GetTicksNS();

        // Convert nanoseconds to seconds
        float deltaTime = static_cast<float>(currentTime - lastTime) / 1'000'000'000.0f;
        lastTime = currentTime;
        return deltaTime;
    }

    bool Game::run()
    {
        dt = getDeltaTime();

        handleEvents();
        if (running)
        {
            update();
            render();
        }
        return running;
    }

    void Game::cleanup()
    {
        if (renderer != nullptr)
        {
            SDL_DestroyRenderer(renderer);
            renderer = nullptr;
        }
        if (window != nullptr)
        {
            SDL_DestroyWindow(window);
            window = nullptr;
        }

        for (int i = 0; i < Constants::kTextures; ++i)
        {
            if (textures[i] != nullptr)
            {
                SDL_DestroyTexture(textures[i]);
                textures[i] = nullptr;
            }
        }

        if (sdlInitialized)
        {
            SDL_Quit();
            sdlInitialized = false;
        }
    }
}
