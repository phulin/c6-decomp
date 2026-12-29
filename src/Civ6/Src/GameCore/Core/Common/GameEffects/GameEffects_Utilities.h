#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects::LexicalConversion {

enum class LexicalType : int { Null = 0, Integer = 1, Real = 2, Text = 3, };

} // namespace GameEffects::LexicalConversion

#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Reconstruction/src/Types/BitwiseHash.inl"

namespace GameEffects {

// Linux XP2 RVA 0x241d5b0, 0x244c010
template<class T, class... Args>
void MakeHash(std::uint64_t& seed, const T& value, Args... args) {
    seed ^= std::MSVC2012::Detail::_Bitwise_hash<T>{}(value) + 0x9e3779b9u +
            (seed << 6) + (seed >> 2);
    MakeHash(seed, args...);
}

} // namespace GameEffects
