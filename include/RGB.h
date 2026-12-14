
#pragma once

#include <algorithm>
#include <cstdint>
#include <cstddef>
#include <stdexcept>
#include <type_traits>

struct RGBA
{
    std::uint8_t r = 0;
    std::uint8_t g = 0;
    std::uint8_t b = 0;
    std::uint8_t a = 255;

    RGBA() = default;

    RGBA(std::uint8_t red, std::uint8_t green, std::uint8_t blue,
         std::uint8_t alpha = 255)
        : r(red), g(green), b(blue), a(alpha) {}

    void addClamped(int dr, int dg, int db,
                    int minVal = 0, int maxVal = 255)
    {
        addClamped(dr, dg, db, 0, minVal, maxVal);
    }

    void addClamped(int dr, int dg, int db, int da,
                    int minVal, int maxVal)
    {
        if (minVal < 0 || maxVal > 255 || minVal > maxVal)
        {
            throw std::invalid_argument("RGBA clamp bounds must satisfy 0 <= min <= max <= 255");
        }

        r = static_cast<std::uint8_t>(
            std::clamp(static_cast<std::int64_t>(r) + dr,
                       static_cast<std::int64_t>(minVal),
                       static_cast<std::int64_t>(maxVal)));

        g = static_cast<std::uint8_t>(
            std::clamp(static_cast<std::int64_t>(g) + dg,
                       static_cast<std::int64_t>(minVal),
                       static_cast<std::int64_t>(maxVal)));

        b = static_cast<std::uint8_t>(
            std::clamp(static_cast<std::int64_t>(b) + db,
                       static_cast<std::int64_t>(minVal),
                       static_cast<std::int64_t>(maxVal)));

        a = static_cast<std::uint8_t>(
            std::clamp(static_cast<std::int64_t>(a) + da,
                       static_cast<std::int64_t>(minVal),
                       static_cast<std::int64_t>(maxVal)));
    }
};

using RGB = RGBA;

static_assert(sizeof(RGBA) == 4, "RGBA must occupy exactly four bytes");
static_assert(std::is_standard_layout_v<RGBA>);
static_assert(std::is_trivially_copyable_v<RGBA>);
static_assert(offsetof(RGBA, r) == 0);
static_assert(offsetof(RGBA, g) == 1);
static_assert(offsetof(RGBA, b) == 2);
static_assert(offsetof(RGBA, a) == 3);
