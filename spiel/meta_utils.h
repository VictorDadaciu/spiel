#pragma once

#include "utils.h"

#include <concepts>
#include <meta>

namespace spl
{
using meta_info = std::meta::info;
using meta_infos = std::vector<meta_info>;

struct null_type final {};

template <typename T>
struct debug_type;

template <typename... Ts>
struct typelist { static constexpr size_t count = sizeof...(Ts); };

static constexpr size_t null_value = std::numeric_limits<size_t>::max();
static constexpr size_t null_value32 = std::numeric_limits<uint32_t>::max();

consteval bool are_unique(std::vector<size_t>);

consteval bool has_physical_size(meta_info);
consteval bool is_template_of(meta_info, meta_info);
consteval bool is_in_types(meta_info, meta_infos);
consteval bool is_descendent_of(meta_info, meta_info);
consteval bool is_nested_in(meta_info, meta_info);
consteval bool is_set(meta_infos);
consteval bool are_convertible_types(meta_info, meta_info);

consteval meta_info base_of(meta_info, size_t=0zu);

consteval meta_infos substitute_all(meta_info, auto);

template <typename T>
concept PhysicalData = has_physical_size(^^T);
}

#include "detail/meta_utils.inl"
