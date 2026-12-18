#include "raylib_common.h"
#include <spiel/table.h>

struct circle
{
    circle(float h) : pos(540, h), r(random(10, 20)), speed(random(-40.f, 40.f)) {}

    Vector2 pos;
    float r;
    float speed;
};

int main()
{
    raylib_init();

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

        // flip, if necessary, and draw
        {
            auto pos = circles.views.pos.begin();
            auto r = circles.views.r.cbegin();
            for (; pos != circles.views.pos.end(); ++pos, ++r)
            {
                flip_if_necessary(pos->x, -*r, screen_width + *r);
                DrawCircleV(*pos, *r, RED);
            }
        }

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
