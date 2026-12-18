
#include "raylib_common.h"
#include <spiel/table_group.h>

namespace props
{
    DERIVE_PROP(length, PROP_ROOT(float));
    DERIVE_PROP(color, PROP_ROOT(Color));
}

struct grayscale_color
{
    grayscale_color(unsigned char value = 0) noexcept : v(value) {}
    grayscale_color(Color c) noexcept : v(static_cast<unsigned char>((c.r + c.g + c.b) / 3)) {}

    operator Color() const noexcept { return Color{ v, v, v, 255 }; }

    unsigned char v{};
};

struct physics_data
{
    physics_data(float h) : pos(540, h), speed(random(-40.f, 40.f)) {}

    Vector2 pos;
    [[=spl::rename("speeds")]]
    float speed;
};

struct circle
{
    circle(float h) : physics(h), r(random(10, 20)), c(random_color()) {}

    [[=spl::flatten]]
    physics_data physics;

    [[=spl::rename("rs")]]
    [[=props::length()]]
    float r;

    [[=spl::rename("cs")]]
    [[=props::color()]]
    Color c;
};

struct square
{
    square(float h) : physics(h), l(random(20, 40)), gc(static_cast<unsigned char>(random(100, 200))) {}

    [[=spl::flatten]]
    physics_data physics;

    [[=spl::rename("ls")]]
    [[=props::length()]]
    float l;

    [[=spl::rename("gcs")]]
    [[=props::color()]]
    grayscale_color gc;
};

struct shapes_group
{
    spl::table<circle> circles;
    spl::table<square> squares;
};

namespace systems
{
SYSTEM flip_and_draw
{
    template <spl::Table T>
    void PROCESS(T& table)
    {
        auto pos = table.views.pos.begin();
        using Shape = typename T::layout;
        auto p = spl::view<props::length>(table).cbegin();
        auto color = spl::view<props::color>(table).cbegin();
        for (; pos != table.views.pos.end(); ++pos, ++p, ++color)
        {
            Color c = static_cast<Color>(*color);
            if constexpr (std::is_same_v<Shape, circle>)
            {
                flip_if_necessary(pos->x, -*p, screen_width + *p);
                DrawCircleV(*pos, *p, c);
            }
            else
            {
                flip_if_necessary(pos->x, -*p, screen_width);
                DrawRectangleV(*pos, Vector2{*p, *p}, c);
            }
        }
    }
};
}

int main()
{
    raylib_init();

    spl::table_group<shapes_group> shapes;
    for (size_t i = 0zu; i < 20; ++i)
    {
        size_t h = 35 * (1 + i);
        if (rand() % 2)
            shapes.tables.circles.push_back(circle(h));
        else
            shapes.tables.squares.push_back(square(h));

    }

    while (!WindowShouldClose())
    {
        spl::apply([](spl::Table auto& table) {
            auto pos = table.views.pos.begin();
            auto s = table.views.speeds.cbegin();
            for (; pos != table.views.pos.end(); ++pos, ++s)
                pos->x += *s * dt;
        }, shapes);

        BeginDrawing();
        ClearBackground(RAYWHITE);

        spl::apply<systems::flip_and_draw>(shapes);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
