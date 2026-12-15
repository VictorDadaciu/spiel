#include <raylib.h>
#include <spiel/table.h>

namespace
{
constexpr int screen_width  = 1080;
constexpr int screen_height = 720;
constexpr int fps = 60;
constexpr float dt = 1.f / fps;

float random(float minimum, float maximum)
{
    return minimum + static_cast<float>(rand() / (RAND_MAX / (maximum - minimum)));
}

int random(int minimum, int maximum)
{
    return minimum + (rand() % (maximum - minimum));
}
}

struct circle
{
    circle(float h) : pos(540, h), r(random(10, 20)), speed(random(-40.f, 40.f)) {}

    Vector2 pos;
    int r;
    float speed;
};

int main()
{
    srand(0);

    InitWindow(screen_width, screen_height, "spiel example: 'simple table'");
    SetTargetFPS(fps);

    spl::table<circle> circles(20zu);
    for (size_t i = 0zu; i < circles.capacity(); ++i)
        circles.push_back(circle(35 * (1 + i)));

    while (!WindowShouldClose())
    {
        // advance
        {
            auto pos = circles.views.pos.begin();
            auto s = circles.views.speed.cbegin();
            for (; pos != circles.views.pos.end(); ++pos, ++s)
                pos->x += *s * dt;
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);

        // draw and teleport, if necessary
        {
            auto pos = circles.views.pos.begin();
            auto r = circles.views.r.cbegin();
            for (; pos != circles.views.pos.end(); ++pos, ++r)
            {
                float left_most = -*r;
                float right_most = screen_width + *r;
                if (pos->x < left_most)
                    pos->x = right_most;
                if (pos->x > right_most)
                    pos->x = left_most;
                DrawCircleV(*pos, *r, RED);
            }
        }

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
