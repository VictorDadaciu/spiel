#pragma once

#include <print>

namespace spl::debug
{
template <typename T> requires (is_template_of(^^T, ^^table))
void print()
{
    std::println("{}", std::meta::display_string_of(^^T));
    std::println("{}", "{");
    template for (constexpr meta_info m : std::define_static_array(std::meta::nonstatic_data_members_of(^^decltype(T::views), std::meta::access_context::unchecked())))
    {
        std::string display_string = std::string(std::meta::display_string_of(std::meta::dealias(^^typename [:type_of(m):]::value_t)));
        std::println("\t{:<15}: [{}]", std::meta::identifier_of(m), display_string);
    }
    std::println("{}", "}");
}
}
