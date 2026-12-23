#pragma once

namespace spl
{
template <size_t PowerOf2> requires (is_power_of_2(PowerOf2))
constexpr size_t next_multiple_of_power_of_2(size_t x)
{
    return (x + PowerOf2 - 1) & -PowerOf2;
}

constexpr size_t next_power_of_2(size_t x)
{
    --x;
    x |= x >> 1;
    x |= x >> 2;
    x |= x >> 4;
    x |= x >> 8;
    x |= x >> 16;
    x |= x >> 32;
    return ++x;
}

constexpr bool is_power_of_2(size_t x)
{
    return x == next_power_of_2(x);
}
}
