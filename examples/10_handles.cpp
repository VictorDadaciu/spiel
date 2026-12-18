#include "raylib_common.h"
#include <spiel/table_group.h>
#include <type_traits>

namespace props
{
    DERIVE_PROP(length, PROP_ROOT(float));
    DERIVE_PROP(color, PROP_ROOT(Color));
}

namespace labels
{
    DEFINE_LABEL(has_mass);
    DEFINE_LABEL(outlined);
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
    Vector2 pos;
    [[=spl::rename("vels")]]
    Vector2 vel;
};

struct [[=labels::outlined()]] [[=spl::handled]]
circle
{
    [[=spl::flatten]]
    physics_data physics;

    [[=spl::rename("rs")]]
    [[=props::length()]]
    float r;

    [[=spl::rename("cs")]]
    [[=props::color()]]
    Color c;
};

struct [[=labels::has_mass()]]
square
{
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
SYSTEM advance
{
    template <spl::Table T>
    void PROCESS(T& table)
    {
        auto pos = table.views.pos.begin();
        auto vel = table.views.vels.begin();
        for (; pos != table.views.pos.end(); ++pos, ++vel)
        {
            if constexpr (T::matches({^^spl::needs<labels::has_mass>}))
                vel->y += 9.8f * dt;
            *pos = *pos + *vel * dt;
        }
    }
};

SYSTEM [[=spl::needs<props::length>]]
shrink_by
{
    template <spl::Table T>
    void PROCESS(T& table, float by)
    {
        for (auto& l : spl::view<props::length>(table))
            l -= by;
    }
};

SYSTEM [[=spl::needs<props::length>]]
unordered_remove_if_too_small
{
    template <spl::Table T>
    static void operator()(T& table)
    {
        table.unordered_remove_if(
            [](T& table, size_t i) {
                return spl::view<props::length>(table)[i] < 0.f;
            });
    }
};

SYSTEM [[=spl::needs<props::length>, =spl::needs<props::color>]]
draw
{
    template <spl::Table T>
    void PROCESS(T& table)
    {
        auto pos = table.views.pos.rbegin();
        using Shape = typename T::layout;
        auto p = spl::view<props::length>(table).crbegin();
        auto color = spl::view<props::color>(table).crbegin();
        for (; pos != table.views.pos.rend(); ++pos, ++p, ++color)
        {
            Color c = static_cast<Color>(*color);
            if constexpr (std::is_same_v<Shape, circle>)
                DrawCircleV(*pos, *p, c);
            else
                DrawRectangleV(*pos, Vector2{*p, *p}, c);
        }
    }
};

SYSTEM [[=spl::needs<labels::outlined>]]
draw_outlines
{
    template <spl::Table T>
    void PROCESS(T& table)
    {
        auto pos = table.views.pos.begin();
        auto p = spl::view<props::length>(table).cbegin();
        for (; pos != table.views.pos.end(); ++pos, ++p)
            DrawCircleLinesV(*pos, *p, BLACK);
    }
};
}

int main()
{
    raylib_init();

    spl::table_group<shapes_group> shapes;
    spl::table_handle<circle> c = shapes.tables.circles.get_handle(0);

    while (!WindowShouldClose())
    {
        shapes.tables.circles.push_back({
            .physics = {
                .pos = {
                    .x = 20,
                    .y = 400,
                },
                .vel = {
                    .x = random(150.f, 200.f),
                    .y = random(-20.f, 20.f)
                },
            },
            .r = static_cast<float>(random(10, 20)),
            .c = random_color()
        });
        shapes.tables.squares.push_back({
            .physics = {
                .pos = {
                    .x = 20,
                    .y = 200,
                },
                .vel = {
                    .x = random(75.f, 100.f),
                    .y = random(-20.f, 20.f),
                },
            },
            .l = static_cast<float>(random(20, 40)),
            .gc = random_color().r
        });

        spl::apply<systems::advance>(shapes);
        spl::apply<systems::shrink_by>(shapes.tables.circles, 0.1f);
        spl::apply<systems::shrink_by>(shapes.tables.squares, 0.06f);

        shapes.apply(systems::unordered_remove_if_too_small{});
        if (!c.valid())
            c = shapes.tables.circles.get_handle(random(0, shapes.tables.circles.count()));

        BeginDrawing();
        ClearBackground(RAYWHITE);

        spl::apply<systems::draw>(shapes);
        spl::apply<systems::draw_outlines>(shapes);
        DrawText(TextFormat("Circles: %ld", shapes.tables.circles.count()), 20, 20, 20, LIGHTGRAY);
        DrawText(TextFormat("Squares: %ld", shapes.tables.squares.count()), 20, 50, 20, LIGHTGRAY);
        DrawText(TextFormat("Total:   %ld", shapes.tables.circles.count() + shapes.tables.squares.count()), 20, 80, 20, LIGHTGRAY);
        DrawText(TextFormat("Watching circle with radius: %lf", shapes.tables.circles[c.index()].r), 700, 20, 20, LIGHTGRAY);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
