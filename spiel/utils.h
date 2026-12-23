#pragma once

#include <cassert>
#include <memory>
#include <cstdlib>

namespace spl
{   
static constexpr size_t cache_line_size = 64zu;

constexpr size_t next_power_of_2(size_t);
constexpr bool is_power_of_2(size_t);

template <size_t Alignment = cache_line_size> requires (is_power_of_2(Alignment))
constexpr size_t next_multiple_of_power_of_2(size_t);

namespace detail
{
    struct aligned_deleter final
    {
        void operator()(std::byte* ptr)
        {
            std::free(ptr);
        }
    };
}

using aligned_bytes = std::unique_ptr<std::byte, detail::aligned_deleter>;
template <size_t Alignment = cache_line_size> requires (is_power_of_2(Alignment))
inline aligned_bytes allocate_aligned_bytes(size_t byte_size)
{
    assert(byte_size > 0zu);
    return aligned_bytes(static_cast<std::byte*>(std::aligned_alloc(Alignment, next_multiple_of_power_of_2<Alignment>(byte_size))));
}
}

#include "detail/utils.inl"
