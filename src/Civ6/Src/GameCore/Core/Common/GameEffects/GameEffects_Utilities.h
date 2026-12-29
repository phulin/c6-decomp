#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects::LexicalConversion {

enum class LexicalType : int { Null = 0, Integer = 1, Real = 2, Text = 3, };

} // namespace GameEffects::LexicalConversion

#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "WIP/ASL.Shared/Public/Emu/MSVC/ASL.MSVCXhash2012.h"

namespace GameEffects {

// Linux XP2 RVA 0x241d5b0, 0x244c010
template<class T, class... Args>
void MakeHash(std::uint64_t& seed, const T& value, Args... args) {
    seed ^= std::MSVC2012::Detail::_Bitwise_hash<T>{}(value) + 0x9e3779b9u +
            (seed << 6) + (seed >> 2);
    MakeHash(seed, args...);
}

} // namespace GameEffects

namespace GameEffects {

inline void MakeHash(uint64_t &) {}

} // namespace GameEffects

namespace GameEffects {

// Linux XP2 RVA 0x242e6e0
template<>
bool ComponentID_LessThan(const GameCore::Unit::Instance* a, const GameCore::Unit::Instance* b) {
    if (!a || !b) return !a && b;
    const auto first = a->GetComponentID();
    return first < b->GetComponentID();
}

// Linux XP2 RVA 0x242e740
template<class T>
bool Index_LessThan(const T* a, const T* b) {
    if (!a || !b) return !a && b;
    return a->GetIndex() < b->GetIndex();
}

} // namespace GameEffects
