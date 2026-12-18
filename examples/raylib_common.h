#pragma once

#include <raylib.h>

#include <ctime>
#include <cstdlib>

static constexpr int screen_width  = 1080;
static constexpr int screen_height = 720;
static constexpr int fps = 60;
static constexpr float dt = 1.f / fps;

inline void raylib_init()
{
    srand((unsigned int)time(nullptr));

    InitWindow(screen_width, screen_height, "spiel example: 'simple table'");
    SetTargetFPS(fps);
}

inline float random(float minimum, float maximum)
{
    return minimum + static_cast<float>(rand() / (RAND_MAX / (maximum - minimum)));
}

inline int random(int minimum, int maximum)
{
    return minimum + (rand() % (maximum - minimum));
}

inline Color random_color()
{
    return Color{
        static_cast<unsigned char>(random(100, 200)),
        static_cast<unsigned char>(random(100, 200)),
        static_cast<unsigned char>(random(100, 200)),
        255,
    };
}

inline void flip_if_necessary(float& x, float minimum, float maximum)
{
    if (x < minimum) x = maximum;
    else if (x > maximum) x = minimum;
}

inline Vector2 operator+(Vector2 a, Vector2 b) noexcept
{
    return Vector2{ a.x + b.x, a.y + b.y };
}

inline Vector2 operator*(Vector2 vec, float mul) noexcept
{
    return Vector2{ vec.x * mul, vec.y * mul };
}
