#include "raylib_common.h"
#include <spiel/table.h>

namespace props
{
    DERIVE_PROP(length, PROP_ROOT(float));
}

struct physics_data
{
    physics_data(float h) : pos(540, h), speed(random(-40.f, 40.f)) {}

    Vector2 pos;
    [[=spl::rename("speeds")]]
    float speed;
};

struct circle
{
    circle(float h) : physics(h), r(random(10, 20)) {}

    [[=spl::flatten]]
    physics_data physics;

    [[=spl::rename("rs")]]
    [[=props::length()]]
    float r;
};

struct square
{
    square(float h) : physics(h), l(random(20, 40)) {}

    [[=spl::flatten]]
    physics_data physics;

    [[=spl::rename("ls")]]
    [[=props::length()]]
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

    template <spl::Table T>
    void flip_and_draw(T& table)
    {
        auto pos = table.views.pos.begin();
        using Shape = typename T::layout;
        auto p = spl::view<props::length>(table).cbegin();
        for (; pos != table.views.pos.end(); ++pos, ++p)
        {
            if constexpr (std::is_same_v<Shape, circle>)
            {
                flip_if_necessary(pos->x, -*p, screen_width + *p);
                DrawCircleV(*pos, *p, RED);
            }
            else
            {
                flip_if_necessary(pos->x, -*p, screen_width);
                DrawRectangleV(*pos, Vector2{*p, *p}, BLUE);
            }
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
