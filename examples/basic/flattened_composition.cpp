
#include "../raylib_common.h"
#include <spiel/table.h>

struct physics_data
{
    physics_data(float h) : pos(540.f, h), speed(random(-40.f, 40.f)) {}

    Vector2 pos;
    [[=spl::rename("speeds")]]
    float speed;
};

struct circle
{
    circle(float h) : physics(h), r(random(10, 20)) {}

    [[=spl::flatten]]
    physics_data physics;
    float r;
};

struct square
{
    square(float h) : physics(h), l(random(20, 40)) {}

    [[=spl::flatten]]
    physics_data physics;
    float l;
};

namespace
{
    void advance(spl::Table auto& table)
    {
        auto pos = table.views.pos.begin();
        auto s = table.views.speeds.cbegin();
        for (; pos != table.views.pos.end(); ++pos, ++s)
            pos->x += *s * dt;
    }

    void flip_and_draw(spl::table<circle>& circles)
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

    void flip_and_draw(spl::table<square>& squares)
    {
        auto pos = squares.views.pos.begin();
        auto l = squares.views.l.cbegin();
        for (; pos != squares.views.pos.end(); ++pos, ++l)
        {
            float left_most = -*l / 2.f;
            float right_most = screen_width + *l / 2.f;
            if (pos->x < left_most)
                pos->x = right_most;
            if (pos->x > right_most)
                pos->x = left_most;
            DrawRectangleV(*pos, Vector2{*l, *l}, BLUE);
        }
    }
}

int main()
{
    raylib_init();

    spl::table<circle> circles;
    spl::table<square> squares;
    for (size_t i = 0zu; i < 20; ++i)
    {
        size_t h = 35 * (1 + i);
        if (rand() % 2)
            circles.push_back(circle(h));
        else
            squares.push_back(square(h));

    }

    while (!WindowShouldClose())
    {
        advance(circles);
        advance(squares);

        BeginDrawing();
        ClearBackground(RAYWHITE);

        flip_and_draw(circles);
        flip_and_draw(squares);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
