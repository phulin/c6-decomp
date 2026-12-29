#pragma once

#include <EASTL/functional.h>
#include <cstddef>

namespace eastl {
// XP2 functional.h:770 declares the primary hash call operator for
// TeamTypes and GossipTypes (DIEs 0x783dc and 0x7a59bf9). The public
// 3.05.02 header only forward declares the primary template.
template<class T>
struct hash {
    std::size_t operator()(const T&) const;
};
} // namespace eastl

// Linux XP2 RVA 0x2b54140
template<class T>
std::size_t eastl::hash<T>::operator()(const T& value) const { return static_cast<std::size_t>(value); }
