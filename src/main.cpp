#include "../include/include.h"

void matrixManipulations(Matrix<RGB> *matrices[], int numMatrices)
{
    for (int i = 0; i < numMatrices; ++i)
    {
        if (matrices[i] == nullptr)
        {
            throw std::invalid_argument("Matrix at index " + std::to_string(i) + " is null");
        }

        Matrix<RGB> &matrix = *matrices[i];
        for (std::size_t row = 0; row < matrices[0]->height(); ++row)
        {
            for (std::size_t col = 0; col < matrices[0]->width(); ++col)
            {
                if (i == 0)
                {
                    if ((row + col) % 2 == 0)
                    {
                        matrix(row, col) = RGB(60, 180, 50);
                    }
                    else
                    {
                        matrix(row, col) = RGB(0, 250, 100);
                    }
                }
            }
        }
    }
}

int main()
{
    SDL_Texture *textures[2] = {nullptr};
    Matrix<RGB> *matrices[2] = {nullptr};
    // 0->BG
    // 1->Ball
    matrices[0] = new Matrix<RGB>(8, 8, RGB(0, 0, 0));
    matrices[1] = nullptr;

    Game::Game game;
    matrixManipulations(matrices, 1);
    if (!game.init(textures, matrices, 1))
        return 1;

    while (game.run())
        ;

    return 0;
}
