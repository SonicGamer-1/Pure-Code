#include "../include/include.h"

#include <algorithm>
#include <cstddef>

void circleMatrix(Matrix<RGBA> &matrix, const RGBA &color)
{
    const int width = static_cast<int>(matrix.width());
    const int height = static_cast<int>(matrix.height());
    if (width <= 0 || height <= 0)
    {
        return;
    }

    const int diameter = std::min(width, height);
    const int centerX2 = width - 1;
    const int centerY2 = height - 1;
    const int r2Sq = diameter * diameter;
    const RGBA transparent{0, 0, 0, 0};

    for (int y = 0; y < height; ++y)
    {
        const int dy2 = 2 * y - centerY2;
        for (int x = 0; x < width; ++x)
        {
            const int dx2 = 2 * x - centerX2;
            const bool insideCircle = (dx2 * dx2 + dy2 * dy2) <= r2Sq;

            matrix(y, x) = insideCircle ? color : transparent;
        }
    }
}

void matrixManipulations(Matrix<RGBA> *matrices[], int numMatrices)
{
    for (int i = 0; i < numMatrices; ++i)
    {
        if (matrices[i] == nullptr)
        {
            throw std::invalid_argument("Matrix at index " + std::to_string(i) + " is null");
        }

        if (i == 1)
        {
            circleMatrix(*matrices[i], RGBA(255, 0, 0));
            continue;
        }

        Matrix<RGBA> &matrix = *matrices[i];
        for (std::size_t row = 0; row < matrices[0]->height(); ++row)
        {
            for (std::size_t col = 0; col < matrices[0]->width(); ++col)
            {
                if (i == 0)
                {
                    if ((row + col) % 2 == 0)
                    {
                        matrix(row, col) = RGBA(60, 180, 50);
                    }
                    else
                    {
                        matrix(row, col) = RGBA(0, 250, 100);
                    }
                }
            }
        }
    }
}

int main()
{
    Matrix<RGBA> *matrices[Constants::kTextures] = {nullptr};
    // 0->BG
    // 1->Ball
    matrices[0] = new Matrix<RGBA>(8, 8, RGBA(0, 0, 0));
    matrices[1] = new Matrix<RGBA>(Constants::kBallTextureSize, Constants::kBallTextureSize, RGBA(0, 0, 0, 0));

    matrixManipulations(matrices, Constants::kTextures);

    Game::Game game;

    if (!game.init(matrices, Constants::kTextures))
    {
        for (int i = 0; i < Constants::kTextures; ++i)
        {
            matrices[i]->data.clear();
            delete matrices[i];
        }
        return -1;
    }

    while (game.run())
        ;

    for (int i = 0; i < Constants::kTextures; ++i)
    {
        matrices[i]->data.clear();
        delete matrices[i];
    }

    return 0;
}
