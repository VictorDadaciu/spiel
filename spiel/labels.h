#pragma once

#include "meta_utils.h"

// TODO: support multiple inheritance for labels and properties
#define SPIEL_DEFINE_LABEL(name) struct name : public spl::label_root {};

#define SPIEL_DERIVE_LABEL(name, base)        \
struct name : public base                   \
{                                           \
    static_assert(spl::Label<base>);        \
};

#ifndef SPIEL_KEEP_PREFIX
#define DEFINE_LABEL    SPIEL_DEFINE_LABEL
#define DERIVE_LABEL    SPIEL_DERIVE_LABEL
#endif

namespace spl
{
struct label_root {};

consteval bool is_label(meta_info);

template <typename T>
concept Label = is_label(^^T);
}

#include "detail/labels.inl"
