#include <raylib.h>

#include <cstdlib>

static constexpr int screen_width  = 1080;
static constexpr int screen_height = 720;
static constexpr int fps = 60;
static constexpr float dt = 1.f / fps;

inline void raylib_init()
{
    srand(0);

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

inline Vector2 operator+(Vector2 a, Vector2 b) noexcept
{
    return Vector2{ a.x + b.x, a.y + b.y };
}

inline Vector2 operator*(Vector2 vec, float mul) noexcept
{
    return Vector2{ vec.x * mul, vec.y * mul };
}
