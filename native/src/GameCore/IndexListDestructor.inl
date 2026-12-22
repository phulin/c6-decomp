#pragma once

#include "GameCore/IndexList.hpp"
#include "Types/VectorLifetime.inl"

namespace GameCore {

// Linux XP2 template IndexList.~IndexList
template<class T, class C, const C& (*F)(), class E>
IndexList<T, C, F, E>::~IndexList() = default;

} // namespace GameCore
