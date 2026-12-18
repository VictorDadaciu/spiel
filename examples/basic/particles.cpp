
#include "../raylib_common.h"
#include <spiel/table.h>
#include <type_traits>

struct physics_data
{
    Vector2 pos;
    [[=spl::rename("vels")]]
    Vector2 vel;
};

struct circle
{
    [[=spl::flatten]]
    physics_data physics;
    [[=spl::rename("rs")]]
    float r;
};

struct square
{
    [[=spl::flatten]]
    physics_data physics;
    [[=spl::rename("ls")]]
    float l;
};

namespace
{
    void advance(spl::Table auto& table)
    {
        auto pos = table.views.pos.begin();
        auto vel = table.views.vels.cbegin();
        for (; pos != table.views.pos.end(); ++pos, ++vel)
            *pos = *pos + *vel * dt;
    }

    void advance_with_gravity(spl::Table auto& table)
    {
        auto pos = table.views.pos.begin();
        auto vel = table.views.vels.begin();
        for (; pos != table.views.pos.end(); ++pos, ++vel)
        {
            vel->y += 9.8f * dt;
            *pos = *pos + *vel * dt;
        }
    }

    template <spl::Table T>
    void shrink_by(T& table, float by)
    {
        using Shape = typename T::layout;
        if constexpr (std::is_same_v<Shape, circle>)
            for (auto& r : table.views.rs)
                r -= by;
        else
            for (auto& l : table.views.ls)
                l -= by;
    }

    void draw(spl::table<circle>& circles)
    {
        auto pos = circles.views.pos.begin();
        auto r = circles.views.rs.cbegin();
        for (; pos != circles.views.pos.end(); ++pos, ++r)
            DrawCircleV(*pos, *r, RED);
    }

    void draw(spl::table<square>& squares)
    {
        auto pos = squares.views.pos.begin();
        auto l = squares.views.ls.cbegin();
        for (; pos != squares.views.pos.end(); ++pos, ++l)
            DrawRectangleV(*pos, Vector2{*l, *l}, BLUE);
    }
}

int main()
{
    raylib_init();

    spl::table<circle> circles;
    spl::table<square> squares;

    while (!WindowShouldClose())
    {
        circles.push_back({
            .physics = {
                .pos = {
                    .x = 20,
                    .y = 400,
                },
                .vel = {
                    .x = random(75.f, 100.f),
                    .y = random(-20.f, 20.f)
                },
            },
            .r = static_cast<float>(random(10, 20))
        });
        squares.push_back({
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
            .l = static_cast<float>(random(20, 40))
        });

        advance(circles);
        advance_with_gravity(squares);

        shrink_by(circles, 0.1f);
        shrink_by(squares, 0.06f);

        circles.unordered_remove_if([](const auto& t, size_t i){
            return t.views.rs[i] < 0.f;
        });
        squares.unordered_remove_if([](const auto& t, size_t i){
            return t.views.ls[i] < 0.f;
        });

        BeginDrawing();
        ClearBackground(RAYWHITE);

        draw(circles);
        draw(squares);
        DrawText(TextFormat("Circles: %ld", circles.count()), 20, 20, 20, LIGHTGRAY);
        DrawText(TextFormat("Squares: %ld", squares.count()), 20, 50, 20, LIGHTGRAY);
        DrawText(TextFormat("Total:   %ld", circles.count() + squares.count()), 20, 80, 20, LIGHTGRAY);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
