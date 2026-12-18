#include "../raylib_common.h"
#include <spiel/table.h>

struct physics_data
{
    physics_data(float h) : pos(540.f, h), speed(random(-40.f, 40.f)) {}

    Vector2 pos;
    float speed;
};

struct circle
{
    circle(float h) : physics(h), r(random(10, 20)) {}

    physics_data physics;
    float r;
};

struct square
{
    square(float h) : physics(h), l(random(20, 40)) {}

    physics_data physics;
    float l;
};

namespace
{
    void advance(spl::Table auto& table)
    {
        for (auto& p : table.views.physics)
            p.pos.x += p.speed * dt;
    }

    void flip_and_draw(spl::table<circle>& circles)
    {
        auto phys = circles.views.physics.begin();
        auto r = circles.views.r.cbegin();
        for (; phys != circles.views.physics.end(); ++phys, ++r)
        {
            float left_most = -*r;
            float right_most = screen_width + *r;
            if (phys->pos.x < left_most)
                phys->pos.x = right_most;
            if (phys->pos.x > right_most)
                phys->pos.x = left_most;
            DrawCircleV(phys->pos, *r, RED);
        }
    }

    void flip_and_draw(spl::table<square>& squares)
    {
        auto phys = squares.views.physics.begin();
        auto l = squares.views.l.cbegin();
        for (; phys != squares.views.physics.end(); ++phys, ++l)
        {
            float left_most = -*l / 2.f;
            float right_most = screen_width + *l / 2.f;
            if (phys->pos.x < left_most)
                phys->pos.x = right_most;
            if (phys->pos.x > right_most)
                phys->pos.x = left_most;
            DrawRectangleV(phys->pos, Vector2{*l, *l}, BLUE);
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
